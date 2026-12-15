#include "Application.h"
#include "Camera.h"
#include "Floor.h"
#include "Enemy.h"

#include "Pipeline.h"


Application* g_app = nullptr;

HRESULT Application::result = S_OK;

Application::Application(HWND& hwnd, Screen screen, std::wstring windowTitle)
	: _hwnd(hwnd), _screen(screen), _windowTitle(windowTitle)
{
}

Application::~Application() {
}

bool Application::Init()
{ 
#if defined(_DEBUG)
	ComPtr<ID3D12Debug> debug;
	if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debug)))) debug->EnableDebugLayer();
#endif
	SetRtvSRGBDesc();

	CreateDevice(); //デバイスの作成

	// CreateDevice の直後
	ComPtr<ID3D12InfoQueue> infoQueue;
	if (SUCCEEDED(_device.As(&infoQueue))) {
		infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_CORRUPTION, TRUE);
		infoQueue->SetBreakOnSeverity(D3D12_MESSAGE_SEVERITY_ERROR, TRUE);
	}
	CreateCMD(); //コマンドリスト, アロケーター, キューの作成
	CreateSwapChain(); // スワップチェーンの作成

	CreateRTV(); //RTVの作成とスワップチェインと紐づけ
	CreateDSV(); //DSVの作成

	SetViewport(); //ビューポートの設定
	SetScissorRect(); //シザー矩形の設定

    CreateFence(); //フェンスの作成

	_pipeline = std::make_unique<Pipeline>();
	_pipeline->Init();

	return true;
}

void Application::Update()
{

}	

void Application::Run()
{
}

void Application::Draw()
{
	
}

//--------------------------------
//runBegin 描画処理の前で行う処理
//--------------------------------
void Application::runBegin(XMFLOAT4 backGroundColor)
{
	//リソースバリア　表示から描画状態へ
	auto bbidx = _swapChain->GetCurrentBackBufferIndex();
	auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(_renderTargets[bbidx].Get(),
		D3D12_RESOURCE_STATE_PRESENT, D3D12_RESOURCE_STATE_RENDER_TARGET);

	_cmdList->ResourceBarrier(1, &barrier);

	//レンダーターゲットの指定
	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = _rtvHeap->GetCPUDescriptorHandleForHeapStart();
	rtvHandle.ptr += bbidx * _device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

	//深度を指定
	D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle = _dsvHeap->GetCPUDescriptorHandleForHeapStart();
	_cmdList->OMSetRenderTargets(1, &rtvHandle, false, &dsvHandle);
	_cmdList->ClearDepthStencilView(dsvHandle, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);

	//画面クリア
	float clearColor[] = { backGroundColor.x, backGroundColor.y, backGroundColor.z, backGroundColor.w };
	_cmdList->ClearRenderTargetView(rtvHandle, clearColor, 0, nullptr);

	_cmdList->RSSetViewports(1, &_viewport);
	_cmdList->RSSetScissorRects(1, &_scissorRect);
}

//--------------------------------
//runEnd 描画処理の後で行う処理
//--------------------------------

void Application::runEnd()
{
	auto bbidx = _swapChain->GetCurrentBackBufferIndex();

	//リソースバリア　描画から表示状態へ
	auto barrier = CD3DX12_RESOURCE_BARRIER::Transition(_renderTargets[bbidx].Get(),
		D3D12_RESOURCE_STATE_RENDER_TARGET, D3D12_RESOURCE_STATE_PRESENT);
	_cmdList->ResourceBarrier(1, &barrier);
	//命令のクローズ
	_cmdList->Close();

	//コマンドリストの実行
	ID3D12CommandList* cmdLists[] = { _cmdList.Get() };
	_cmdQueue->ExecuteCommandLists(1, cmdLists);

	//待ち
	_cmdQueue->Signal(_fence.Get(), ++_fenceValue);

	if (_fence->GetCompletedValue() != _fenceValue)
	{
		HANDLE event = CreateEvent(nullptr, false, false, nullptr);
		_fence->SetEventOnCompletion(_fenceValue, event);
		WaitForSingleObject(event, INFINITE);
		CloseHandle(event);
	}
	//キューをクリア
	_cmdAllocator->Reset();

	//コマンドリストをためるための準備
	_cmdList->Reset(_cmdAllocator.Get(), nullptr);

	//スワップチェーンの更新
	_swapChain->Present(1, 0);
}

bool Application::ResizeBackBuffer()
{
	RECT rect{};
	GetClientRect(_hwnd, &rect);
	const UINT width = static_cast<UINT>(rect.right - rect.left);
	const UINT height = static_cast<UINT>(rect.bottom - rect.top);
	if (width == 0 || height == 0) return false;
	if (width == _screen.width && height == _screen.height) return true;

	WaitGpu();

	for(auto& target : _renderTargets)
	{
		target.Reset();
	}

	_dsvBuffer.Reset();

	if (FAILED(_swapChain->ResizeBuffers(0, 0, 0, DXGI_FORMAT_R8G8B8A8_UNORM, DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH))) return false;

	DXGI_SWAP_CHAIN_DESC1 desc{};	
	if (FAILED(_swapChain->GetDesc1(&desc))) return false;
	
    _screen = { desc.Width, desc.Height };

	CreateRTV();
	CreateDSV();
	SetViewport();
	SetScissorRect();

	isScreenResized = true;

	return true;
}

void Application::WaitGpu()
{
	_cmdQueue->Signal(_fence.Get(), ++_fenceValue);
	if (_fence->GetCompletedValue() < _fenceValue)
	{
		HANDLE event = CreateEvent(nullptr, FALSE, FALSE, nullptr);
		if (!event) return;

		_fence->SetEventOnCompletion(_fenceValue, event);
		WaitForSingleObject(event, INFINITE);
		CloseHandle(event);
	}
}



/// <summary>
/// ここから先は何かしらを作成している関数
/// </summary>

void Application::CreateDevice() {
	//フィーチャーレベル
	D3D_FEATURE_LEVEL levels[] = {
		D3D_FEATURE_LEVEL_12_1,
		D3D_FEATURE_LEVEL_12_0,
		D3D_FEATURE_LEVEL_11_1,
		D3D_FEATURE_LEVEL_11_0,
	};
	if(FAILED(CreateDXGIFactory2(0, IID_PPV_ARGS(&_dxgiFactory))))
	{
		assert(0);
	}

	std::vector<ComPtr<IDXGIAdapter>> adapters;
	ComPtr<IDXGIAdapter> tmpAdapter;
	for(int i = 0; _dxgiFactory->EnumAdapters(i, &tmpAdapter) != DXGI_ERROR_NOT_FOUND; ++i)
	{	
		adapters.push_back(tmpAdapter);
	}

	for (auto& ad : adapters)
	{
		//説明書が入る
		DXGI_ADAPTER_DESC desc;
		ad->GetDesc(&desc);
		std::wstring strDesc = desc.Description;
		//探しているGPUの名前が含まれているか確認
		if (strDesc.find(_adapterName) != std::wstring::npos)
		{
			tmpAdapter = ad;
			break;
		}
	}

	//デバイスの作成
	for (auto l : levels)
	{
		if(D3D12CreateDevice(tmpAdapter.Get(), l, IID_PPV_ARGS(_device.ReleaseAndGetAddressOf())) == S_OK)
		{
			_featureLevel = l;
			break;
		}
	}

}

void Application::CreateCommandAllocator() {
	result = _device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT, 
		IID_PPV_ARGS(_cmdAllocator.ReleaseAndGetAddressOf()));
}

void Application::CreateCommandList() {
	//コマンドリストの作成
	result = _device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT, 
		_cmdAllocator.Get(), nullptr, 
		IID_PPV_ARGS(_cmdList.ReleaseAndGetAddressOf()));
}

void Application::CreateCommandQueue() {
	D3D12_COMMAND_QUEUE_DESC desc{};
	
	desc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;
	desc.NodeMask = 0;
	desc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;	
	desc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;

	//コマンドキューの作成
	result = _device->CreateCommandQueue(&desc, IID_PPV_ARGS(_cmdQueue.ReleaseAndGetAddressOf()));
}

void Application::CreateCMD() {
	//コマンドアロケーターの作成
	CreateCommandAllocator();
	//コマンドリストの作成
	CreateCommandList();
	//コマンドキューの作成
	CreateCommandQueue();
}

void Application::CreateSwapChain() {

	DXGI_SWAP_CHAIN_DESC1 swapChainDesc{};

 swapChainDesc.Width = _screen.width;
	swapChainDesc.Height = _screen.height;
	swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	swapChainDesc.Stereo = false;
	swapChainDesc.SampleDesc.Count = 1;
	swapChainDesc.SampleDesc.Quality = 0;
	swapChainDesc.BufferUsage = DXGI_USAGE_BACK_BUFFER;
	swapChainDesc.BufferCount = renderTargetCount;
	swapChainDesc.Scaling = DXGI_SCALING_STRETCH;
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;
	swapChainDesc.AlphaMode = DXGI_ALPHA_MODE_UNSPECIFIED;
	swapChainDesc.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;

	//スワップチェーンの作成
	result = _dxgiFactory->CreateSwapChainForHwnd(
		_cmdQueue.Get(),
		_hwnd,
		&swapChainDesc,
		nullptr,
		nullptr,
		(IDXGISwapChain1**)_swapChain.ReleaseAndGetAddressOf()
	);
}

void Application::CreateRTVDescHeap() {
	D3D12_DESCRIPTOR_HEAP_DESC desc{};

	desc.NumDescriptors = renderTargetCount;
	desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;

	result = _device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(_rtvHeap.ReleaseAndGetAddressOf()));
}

void Application::CreateRTV() {
	//RTVディスクリプタヒープの作成
	CreateRTVDescHeap();
	
	D3D12_CPU_DESCRIPTOR_HANDLE handle = _rtvHeap->GetCPUDescriptorHandleForHeapStart();
	//レンダーターゲットビューの作成
	for (int i = 0; i < renderTargetCount; ++i)
	{
		result = _swapChain->GetBuffer(i, IID_PPV_ARGS(_renderTargets[i].ReleaseAndGetAddressOf()));
		_device->CreateRenderTargetView(_renderTargets[i].Get(), &_rtvSRGBDesc, handle);
		handle.ptr += _device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	}
}


void Application::CreateDSV() {
	//ヒープの設定
	D3D12_HEAP_PROPERTIES heapProps{};
	heapProps.Type = D3D12_HEAP_TYPE_DEFAULT;

	//深度バッファの設定
	D3D12_RESOURCE_DESC resDesc{};
	resDesc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
	resDesc.Format = DXGI_FORMAT_D32_FLOAT;
	resDesc.Width = _screen.width;
	resDesc.Height = _screen.height;
	resDesc.DepthOrArraySize = 1;
	resDesc.MipLevels = 1;
	resDesc.SampleDesc.Count = 1;
	resDesc.Flags = D3D12_RESOURCE_FLAG_ALLOW_DEPTH_STENCIL;
	
	//深度バッファのクリア値の設定
	CD3DX12_CLEAR_VALUE clearValue(DXGI_FORMAT_D32_FLOAT, 1.0f, 0);

	//深度バッファの作成
	result = _device->CreateCommittedResource(
		&heapProps,
		D3D12_HEAP_FLAG_NONE,
		&resDesc,
		D3D12_RESOURCE_STATE_DEPTH_WRITE,
		&clearValue,
		IID_PPV_ARGS(_dsvBuffer.ReleaseAndGetAddressOf())
	);
	
	//DSVとDSVディスクリプタヒープの作成
	CreateDSVDescHeap();
}

void Application::CreateDSVDescHeap()
{
	//DSVディスクリプタヒープの作成
	D3D12_DESCRIPTOR_HEAP_DESC desc{};
	desc.NumDescriptors = 1;
	desc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_DSV;
	desc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
	result = _device->CreateDescriptorHeap(&desc, IID_PPV_ARGS(_dsvHeap.ReleaseAndGetAddressOf()));

	//DSVの設定
	D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc = {};
	dsvDesc.Format = DXGI_FORMAT_D32_FLOAT;
	dsvDesc.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;
	dsvDesc.Flags = D3D12_DSV_FLAG_NONE;

	D3D12_CPU_DESCRIPTOR_HANDLE handle = _dsvHeap->GetCPUDescriptorHandleForHeapStart();
	//DSVの作成
	_device->CreateDepthStencilView(_dsvBuffer.Get(), &dsvDesc, handle);

}



void Application::CreateFence() {
	result = _device->CreateFence(_fenceValue, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(_fence.ReleaseAndGetAddressOf()));
}

//--------------------------------
//設定関数
//--------------------------------
void Application::SetRtvSRGBDesc() {
	_rtvSRGBDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
	_rtvSRGBDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;
	_rtvSRGBDesc.Texture2D.MipSlice = 0;
	_rtvSRGBDesc.Texture2D.PlaneSlice = 0;
}

void Application::SetViewport() {
	_viewport.TopLeftX = 0.0f;
	_viewport.TopLeftY = 0.0f;
 _viewport.Width = static_cast<float>(_screen.width);
	_viewport.Height = static_cast<float>(_screen.height);
	_viewport.MinDepth = 0.0f;
	_viewport.MaxDepth = 1.0f;
}

void Application::SetScissorRect() {
	_scissorRect.left = 0;
	_scissorRect.top = 0;
	_scissorRect.right = _scissorRect.left + _screen.width;
	_scissorRect.bottom = _scissorRect.top + _screen.height;
}

void Application::SetEnemy(Enemy* enemy) {
	_enemies.push_back(enemy); 
	enemy->SetIndex(static_cast<int>(_enemies.size() - 1)); 
}



