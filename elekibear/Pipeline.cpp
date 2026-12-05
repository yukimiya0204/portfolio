#include "Pipeline.h"
#include "Application.h"
#include <d3dcompiler.h>
#include <iterator>

#pragma comment(lib, "d3dcompiler.lib")

HRESULT Pipeline::result = S_OK;	


Pipeline::Pipeline()
{
	Init();
}

Pipeline::~Pipeline() {
}


void Pipeline::Init() {
	CreateInputLayout();

	_basicVSFile = L"BasicVertexShader.hlsl";
	_basicPSFile = L"BasicPixelShader.hlsl";
	std::string entryPointVS = "BasicVS";
	std::string entryPointPS = "BasicPS";

  result = SetShader(
		_basicVSFile, _basicPSFile, 
		entryPointVS, entryPointPS, 
		_basicVSBlob, _basicPSBlob);
   if (FAILED(result)) assert(0);

   entryPointVS = "PlayerVS";
   entryPointPS = "PlayerPS";

	result = SetShader(
		_basicVSFile, _basicPSFile, 
		entryPointVS, entryPointPS, 
		_playerVSBlob, _playerPSBlob);
	if (FAILED(result)) assert(0);

	entryPointVS = "ModelVS";	
	entryPointPS = "ModelPS";

	result = SetShader(
		_basicVSFile, _basicPSFile,
		entryPointVS, entryPointPS,
		_modelVSBlob, _modelPSBlob);
	if (FAILED(result)) assert(0);


	entryPointVS = "UIVS";
	entryPointPS = "UIPS";

	result = SetShader(
		_basicVSFile, _basicPSFile,
		entryPointVS, entryPointPS,
		_uiVSBlob, _uiPSBlob);
	if (FAILED(result)) assert(0);

	result = CreateRootSignature();
	if(FAILED(result)) {
		OutputDebugStringA("Failed to create root signature.");
		return;
	}

	CreatePipelineState();
}

HRESULT Pipeline::SetShader(
	std::wstring vsFile, std::wstring psFile, 
	std::string entryPointVS,std::string entryPointPS,
	ComPtr<ID3DBlob>& _vsBlob, ComPtr<ID3DBlob>& _psBlob
) {
  ComPtr<ID3DBlob> errorBlob;

	result = D3DCompileFromFile(vsFile.c_str(),
		nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
		entryPointVS.c_str(), "vs_5_0",
		D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
       0, _vsBlob.ReleaseAndGetAddressOf(), errorBlob.GetAddressOf());

	if (FAILED(result)) {
		if(result == HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)) {
			OutputDebugStringA("Vertex shader file not found.");
		} else if (errorBlob) {
			OutputDebugStringA((char*)errorBlob->GetBufferPointer());
		}
		return result;
	}

	result = D3DCompileFromFile(psFile.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
		entryPointPS.c_str(), "ps_5_0",
		D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
       0, _psBlob.ReleaseAndGetAddressOf(), errorBlob.ReleaseAndGetAddressOf());

	if (FAILED(result)) {
		if (result == HRESULT_FROM_WIN32(ERROR_FILE_NOT_FOUND)) {
			OutputDebugStringA("Pixel shader file not found.");
		}
		else if (errorBlob) {
			OutputDebugStringA((char*)errorBlob->GetBufferPointer());
		}
	}
	return result;
}

void Pipeline::CreateInputLayout() {
	_normalIL[0] = { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_normalIL[1] = { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
    
	_playerIL[0] = { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_playerIL[1] = { "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_playerIL[2] = { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_playerIL[3] = { "BONE_NO", 0, DXGI_FORMAT_R16G16_UINT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_playerIL[4] = { "WEIGHT", 0, DXGI_FORMAT_R8_UINT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_playerIL[5] = { "EDGE_FLG", 0, DXGI_FORMAT_R8_UINT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };

	_modelIL[0] = { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_modelIL[1] = { "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_modelIL[2] = { "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_modelIL[3] = { "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_modelIL[4] = { "COLOR", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_modelIL[5] = { "BONE_INDICES", 0, DXGI_FORMAT_R32G32B32A32_UINT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
	_modelIL[6] = { "BONE_WEIGHTS", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, D3D12_APPEND_ALIGNED_ELEMENT, D3D12_INPUT_CLASSIFICATION_PER_VERTEX_DATA, 0 };
}	


HRESULT Pipeline::CreateRootSignature() {
	CD3DX12_DESCRIPTOR_RANGE textureRange;
	textureRange.Init(D3D12_DESCRIPTOR_RANGE_TYPE_SRV, 1, 0);

	CD3DX12_ROOT_PARAMETER rootParams[_rootParamNum] = {};
	rootParams[0].InitAsConstants(2, 0);		//ルート定数設定 : [b0] : スクリーン情報
	rootParams[1].InitAsConstantBufferView(1);	//定数バッファビューの設定 : [b1] : ワールド行列
	rootParams[2].InitAsConstantBufferView(2);	//定数バッファビューの設定 : [b2] : ビュー行列
	rootParams[3].InitAsConstantBufferView(3);	//定数バッファビューの設定 : [b3] : ボーン行列
	rootParams[4].InitAsDescriptorTable(1, &textureRange, D3D12_SHADER_VISIBILITY_PIXEL);


	CD3DX12_STATIC_SAMPLER_DESC samplerDesc[_samplerNum] = {}; //サンプラーの設定 : [s0]
	samplerDesc[0].Init(0); //サンプラーの設定

	CD3DX12_ROOT_SIGNATURE_DESC rootSignatureDesc{};
	rootSignatureDesc.Init(_rootParamNum, rootParams, _samplerNum, samplerDesc, D3D12_ROOT_SIGNATURE_FLAG_ALLOW_INPUT_ASSEMBLER_INPUT_LAYOUT);

	ComPtr<ID3DBlob> _signatureBlob = nullptr;
	ComPtr<ID3DBlob> _errorBlob = nullptr;

	result = D3D12SerializeRootSignature(&rootSignatureDesc, D3D_ROOT_SIGNATURE_VERSION_1, &_signatureBlob, &_errorBlob);
	if(FAILED(result)) {
      if (_errorBlob) OutputDebugStringA(static_cast<const char*>(_errorBlob->GetBufferPointer()));
		return result;
	}

	result = g_app->GetDevice()->CreateRootSignature(0, _signatureBlob->GetBufferPointer(), _signatureBlob->GetBufferSize(), IID_PPV_ARGS(&_rootSignature));
	if(FAILED(result)) {
		OutputDebugStringA("Failed to create root signature.");
		return result;
	}

	return result;
}

D3D12_GRAPHICS_PIPELINE_STATE_DESC Pipeline::CreatePipelineDesc() const {
	D3D12_GRAPHICS_PIPELINE_STATE_DESC gpipeline = {};

	//ルートシグネチャ・シェーダー
	gpipeline.pRootSignature = _rootSignature.Get();
	gpipeline.VS = CD3DX12_SHADER_BYTECODE(_basicVSBlob.Get());
	gpipeline.PS = CD3DX12_SHADER_BYTECODE(_basicPSBlob.Get());

	//サンプルマスク
	gpipeline.SampleMask = D3D12_DEFAULT_SAMPLE_MASK;
	//ブレンド
	gpipeline.BlendState = CD3DX12_BLEND_DESC(D3D12_DEFAULT);
	//ラスタライザー
	gpipeline.RasterizerState = CD3DX12_RASTERIZER_DESC(D3D12_DEFAULT);
	gpipeline.RasterizerState.CullMode = D3D12_CULL_MODE_NONE;

	//深度
	gpipeline.DepthStencilState.DepthEnable = true;
	gpipeline.DepthStencilState.DepthWriteMask = D3D12_DEPTH_WRITE_MASK_ALL;
	gpipeline.DepthStencilState.DepthFunc = D3D12_COMPARISON_FUNC_LESS;
	gpipeline.DSVFormat = DXGI_FORMAT_D32_FLOAT;
	gpipeline.DepthStencilState.StencilEnable = false;

	//頂点レイアウト
	gpipeline.InputLayout.pInputElementDescs = _normalIL;
	gpipeline.InputLayout.NumElements = std::size(_normalIL);
	
	gpipeline.IBStripCutValue = D3D12_INDEX_BUFFER_STRIP_CUT_VALUE_DISABLED;
	gpipeline.PrimitiveTopologyType = D3D12_PRIMITIVE_TOPOLOGY_TYPE_TRIANGLE;

	gpipeline.NumRenderTargets = 1;
   gpipeline.RTVFormats[0] = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

	gpipeline.SampleDesc.Count = 1;
	gpipeline.SampleDesc.Quality = 0;

	return gpipeline;
}

void Pipeline::CreatePipelineState() {
    if (!_rootSignature || !_basicVSBlob || !_basicPSBlob 
		|| 
		!_playerVSBlob || !_playerPSBlob
		||
		!_uiVSBlob || !_uiPSBlob) return;

	D3D12_GRAPHICS_PIPELINE_STATE_DESC gpipeline = CreatePipelineDesc();
	result = g_app->GetDevice()->CreateGraphicsPipelineState(&gpipeline, IID_PPV_ARGS(&_normalPSO));
	if(FAILED(result)) {
		OutputDebugStringA("Failed to create pipeline state.");
		return;
	}

	gpipeline.VS = CD3DX12_SHADER_BYTECODE(_uiVSBlob.Get());
	gpipeline.PS = CD3DX12_SHADER_BYTECODE(_uiPSBlob.Get());
	result = g_app->GetDevice()->CreateGraphicsPipelineState(&gpipeline, IID_PPV_ARGS(&_uiPSO));
	if (FAILED(result)) {
		OutputDebugStringA("Failed to create pipeline state.");
		return;
	}

	gpipeline.VS = CD3DX12_SHADER_BYTECODE(_playerVSBlob.Get());
	gpipeline.PS = CD3DX12_SHADER_BYTECODE(_playerPSBlob.Get());
	gpipeline.InputLayout = { _playerIL, static_cast<UINT>(std::size(_playerIL)) };
	result = g_app->GetDevice()->CreateGraphicsPipelineState(&gpipeline, IID_PPV_ARGS(&_playerPSO));
	if (FAILED(result)) {
		OutputDebugStringA("Failed to create player graphics pipeline state.\n");
	}

	gpipeline.VS = CD3DX12_SHADER_BYTECODE(_modelVSBlob.Get());
	gpipeline.PS = CD3DX12_SHADER_BYTECODE(_modelPSBlob.Get());
	gpipeline.InputLayout = { _modelIL, static_cast<UINT>(std::size(_modelIL)) };
	result = g_app->GetDevice()->CreateGraphicsPipelineState(&gpipeline, IID_PPV_ARGS(&_modelPSO));
	if(FAILED(result)) {
		OutputDebugStringA("Failed to create model graphics pipeline state.\n");
	}

}

void Pipeline::Run() {
	//ルートシグネチャの設定
	g_app->GetCmdList()->SetGraphicsRootSignature(_rootSignature.Get());
	//パイプラインステートの設定
	g_app->GetCmdList()->SetPipelineState(_normalPSO.Get());
}