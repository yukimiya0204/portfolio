#pragma once

#include <d3d12.h>
#include <d3dx12.h>
#include <wrl.h>
#include <DirectXTex.h>

#pragma	comment(lib, "DirectXTex.lib")


using Microsoft::WRL::ComPtr;
using namespace DirectX;


class BaseTex
{
private:
	static HRESULT result;
	
	TexMetadata metaData = {};
	ScratchImage scratchImage = {};

	static constexpr unsigned int _srvNum = 1; //SRVの数
	static constexpr unsigned int _pixelWidth = 256; //テクスチャの幅	
	static constexpr unsigned int _pixelHeight = 256; //テクスチャの高さ
	static constexpr unsigned int _pixelSize = 4; //テクスチャのピクセルサイズ(RGBA)
	static constexpr unsigned int _divideNum = 16; // 格子模様の分割数(2の累乗)

protected:
	

	ComPtr<ID3D12Resource> _textureBuffer;
	D3D12_SHADER_RESOURCE_VIEW_DESC _srvDesc = {};

	std::wstring _texPath;

	void CreateSRVDesc();
	virtual void CreateTextureData();
	virtual void LoadTextureData();
	
	void CreateTextureBuffer(size_t width, size_t height);

	void CreateLoadTextureBuffer();
public:
	BaseTex(const std::wstring& texPath); //削除 load用 
	BaseTex(const std::string& texPath);  //削除
	BaseTex() = default;
	~BaseTex();

	virtual void Init();

	ComPtr<ID3D12Resource> GetTextureBuffer() { return _textureBuffer; }
	D3D12_SHADER_RESOURCE_VIEW_DESC GetSrvDesc() { return _srvDesc; }
};