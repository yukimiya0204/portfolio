#pragma once

#include <d3d12.h>
#include <wrl.h>
#include <string>
#include <d3dx12.h>

#pragma comment(lib, "d3d12.lib")

using Microsoft::WRL::ComPtr;

class Pipeline
{
private:
	static HRESULT result;

	//パイプラインオブジェクト
	ComPtr <ID3D12PipelineState> _normalPSO; //パイプラインステートオブジェクト
	ComPtr<ID3D12PipelineState> _playerPSO;
	ComPtr<ID3D12PipelineState> _modelPSO;
	//多分消す
	ComPtr <ID3D12PipelineState> _uiPSO;
	
	//normalPSOとplayerPSO共通
	ComPtr <ID3D12RootSignature> _rootSignature; //ルートシグネチャ
	static constexpr unsigned int _descTblNum = 4; //ディスクリプタテーブルのサイズ
	static constexpr unsigned int _rootParamNum = 4; //ルートパラメータの数
	static constexpr unsigned int _samplerNum = 1; //サンプラーの数


	//シェーダー
	//normalPSO
	ComPtr<ID3DBlob> _basicVSBlob = nullptr; //頂点シェーダーのバイナリ
	ComPtr<ID3DBlob> _basicPSBlob = nullptr; //ピクセルシェーダーのバイナリ
	std::wstring _basicVSFile; //頂点シェーダーのファイル名
	std::wstring _basicPSFile; //ピクセルシェーダーのファイル名
	//playerPSO
	ComPtr<ID3DBlob> _playerVSBlob = nullptr;
	ComPtr<ID3DBlob> _playerPSBlob = nullptr;

	//modelPSO fbxファイルのモデル
	ComPtr<ID3DBlob> _modelVSBlob = nullptr;
	ComPtr<ID3DBlob> _modelPSBlob = nullptr;

	//uiPSO
	ComPtr<ID3DBlob> _uiVSBlob = nullptr;
	ComPtr<ID3DBlob> _uiPSBlob = nullptr;


	//入力レイアウト
	D3D12_INPUT_ELEMENT_DESC _normalIL[2];
	D3D12_INPUT_ELEMENT_DESC _playerIL[6];
	D3D12_INPUT_ELEMENT_DESC _modelIL[5];
	
	

	D3D12_GRAPHICS_PIPELINE_STATE_DESC CreatePipelineDesc() const;

public:
	Pipeline();
    ~Pipeline();

	HRESULT CreateRootSignature();
	void CreatePipelineState();
	void CreateInputLayout();

	HRESULT SetShader(
		std::wstring vsFile, std::wstring psFile, 
		std::string entryPointVS, std::string entryPointPS,
		ComPtr<ID3DBlob>& _vsBlob, ComPtr<ID3DBlob>& _psBlob);
	ComPtr<ID3D12PipelineState> GetNormalPSO() { return _normalPSO; }
	ComPtr<ID3D12PipelineState> GetPlayerPSO() const { return _playerPSO; }
	ComPtr<ID3D12PipelineState> GetModelPSO() const { return _modelPSO; }
	ComPtr<ID3D12PipelineState> GetUiPSO() const { return _uiPSO; }

	ComPtr<ID3D12RootSignature> GetRootSignature() { return _rootSignature; }

	static Pipeline& GetInstance();

    void Init();
	void Run();
};