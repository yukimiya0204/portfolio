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
	ComPtr<ID3D12PipelineState> _modelPSO;
    ComPtr<ID3D12PipelineState> _focusPSO;
	ComPtr<ID3D12PipelineState> _color2DPSO;
	//多分消す
	ComPtr <ID3D12PipelineState> _uiPSO;
	
	ComPtr <ID3D12RootSignature> _rootSignature; //ルートシグネチャ
	static constexpr unsigned int _descTblNum = 5; //ディスクリプタテーブルのサイズ
	static constexpr unsigned int _rootParamNum = 5; //ルートパラメータの数
	static constexpr unsigned int _samplerNum = 1; //サンプラーの数


	//シェーダー
	//normalPSO
	ComPtr<ID3DBlob> _basicVSBlob = nullptr; //頂点シェーダーのバイナリ
	ComPtr<ID3DBlob> _basicPSBlob = nullptr; //ピクセルシェーダーのバイナリ
	std::wstring _basicVSFile; //頂点シェーダーのファイル名
	std::wstring _basicPSFile; //ピクセルシェーダーのファイル名

	//modelPSO fbxファイルのモデル
	ComPtr<ID3DBlob> _modelVSBlob = nullptr;
	ComPtr<ID3DBlob> _modelPSBlob = nullptr;

	//uiPSO
	ComPtr<ID3DBlob> _uiVSBlob = nullptr;
	ComPtr<ID3DBlob> _uiPSBlob = nullptr;

    //color2DPSO
	ComPtr<ID3DBlob> _color2DVSBlob = nullptr;
	ComPtr<ID3DBlob> _color2DPSBlob = nullptr;


	//入力レイアウト
	D3D12_INPUT_ELEMENT_DESC _normalIL[2];
	D3D12_INPUT_ELEMENT_DESC _modelIL[7];
 D3D12_INPUT_ELEMENT_DESC _color2DIL[3];
	
	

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
	ComPtr<ID3D12PipelineState> GetModelPSO() const { return _modelPSO; }
	ComPtr<ID3D12PipelineState> GetUiPSO() const { return _uiPSO; }
	ComPtr<ID3D12PipelineState> GetFocusPSO() const { return _focusPSO; }
   ComPtr<ID3D12PipelineState> GetColor2DPSO() const { return _color2DPSO; }

	ComPtr<ID3D12RootSignature> GetRootSignature() { return _rootSignature; }

	static Pipeline& GetInstance();

    void Init();
	void Run();
};