#pragma once
#include <Windows.h>
#include <tchar.h>
#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <DirectXMath.h>
#include <vector>
#include <map>
#include <d3dcompiler.h>
#include <DirectXTex.h>
#include <wrl.h>
#include <string>
#include "common/struct.h"

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

using Microsoft::WRL::ComPtr;
using namespace DirectX;

class Pipeline;
class Enemy;
class Actor;

class Application
{
	
private:
	static HRESULT result;

	HWND& _hwnd;

	std::unique_ptr<Pipeline> _pipeline;

	//ウィンドウサイズ・名前
	Screen _screen;
	std::wstring _windowTitle;
	std::wstring _adapterName = L"NVIDEA";
	static const unsigned int renderTargetCount = 2; //レンダーターゲットの数
	//DXGI
	ComPtr <IDXGISwapChain4> _swapChain;
	ComPtr <IDXGIFactory6> _dxgiFactory;

	//DirectX12
	ComPtr <ID3D12Device> _device;
	D3D_FEATURE_LEVEL _featureLevel = D3D_FEATURE_LEVEL_12_1;

	ComPtr <ID3D12CommandAllocator> _cmdAllocator;
	ComPtr <ID3D12GraphicsCommandList> _cmdList;
	ComPtr <ID3D12CommandQueue> _cmdQueue;

	ComPtr <ID3D12DescriptorHeap> _rtvHeap;
	ComPtr <ID3D12Resource> _renderTargets[renderTargetCount];
	D3D12_RENDER_TARGET_VIEW_DESC _rtvSRGBDesc = {};

	ComPtr <ID3D12DescriptorHeap> _dsvHeap;
	ComPtr <ID3D12Resource> _dsvBuffer;

	CD3DX12_VIEWPORT _viewport;
	CD3DX12_RECT _scissorRect;

	//フェンス
	ComPtr <ID3D12Fence> _fence;
	UINT64 _fenceValue = 0;

	//敵全体
	std::vector<Enemy*> _enemies;
	//オブジェクト
	std::vector<Actor*> _actors;
	//設定
	void SetRtvSRGBDesc();	

	//オブジェクト作成関数
	void CreateSwapChain();
	void CreateDevice();

	void CreateCMD();
	void CreateCommandList();
	void CreateCommandAllocator();
	void CreateCommandQueue();

	void CreateRTVDescHeap();
	void CreateRTV();

	void CreateDSVDescHeap();
	void CreateDSV();

	void SetViewport();
	void SetScissorRect();

	void CreateFence();
	
public:
	bool Init();
	void Update();
	void Run();
	void Draw();
	void runBegin(XMFLOAT4 backGroundColor);
	void runEnd();
	//後処理
	void Terminate();
	bool ResizeBackBuffer();

	Application(HWND& hwnd, Screen screen, std::wstring windowTitle);
	~Application();

	//Get関数
	ComPtr <IDXGISwapChain4> GetSwapChain() { return _swapChain; }
	ComPtr<ID3D12Device> GetDevice() { return _device; }
	ComPtr<ID3D12GraphicsCommandList> GetCmdList() { return _cmdList; }
    unsigned int GetWindowWidth() const { return _screen.width; }
	unsigned int GetWindowHeight() const { return _screen.height; }
	Pipeline* GetPipeline() { return _pipeline.get(); }

	void SetEnemy(Enemy* enemy) { _enemies.push_back(enemy); }
	std::vector<Enemy*> GetEnemies() { return _enemies; }

	void SetActor(Actor* actor) { _actors.push_back(actor); }
	std::vector<Actor*> GetActors() { return _actors; }
};

extern Application* g_app; //グローバル変数