#include "BaseTex.h"
#include "Application.h"
#include "../loader/AssimpLoader.h"

//std::string からstd::wstring への変換
std::wstring StringToWideString(const std::string str)
{
	auto num1 = MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS, str.c_str(), -1, nullptr, 0);
	if (num1 <= 0) {
		return L"";
	}

	std::wstring wstr;
	wstr.resize(static_cast<size_t>(num1 - 1));

	auto num2 = MultiByteToWideChar(CP_ACP, MB_PRECOMPOSED | MB_ERR_INVALID_CHARS, str.c_str(), -1, wstr.data(), num1);
	assert(num1 == num2);

	return wstr;
}

std::string WideToUtf8(const std::wstring& wstr)
{
	if (wstr.empty()) return {};
	const int size = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
	std::string out(size - 1, '\0');
	WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, out.data(), size, nullptr, nullptr);
	return out;
}

std::wstring GetFileExtension(const std::wstring& path)
{
	auto idx = path.rfind(L'.');
	if (idx == std::wstring::npos || idx + 1 >= path.size()) {
		return L"";
	}
	return path.substr(idx + 1, path.length() - idx - 1);
}

HRESULT BaseTex::result = S_OK;

BaseTex::BaseTex(const std::wstring& texPath) : _texPath(texPath)
{
	Init();
}

BaseTex::BaseTex(const std::string& texPath) : _texPath(StringToWideString(texPath))
{
	Init();
}

BaseTex::~BaseTex()
{
}

void BaseTex::Init() {
	
	if (!_texPath.empty()) {
		OutputDebugStringA("LoadTextureData\n");
		LoadTextureData();
	}
	else
		CreateTextureData();

	CreateSRVDesc();
}

//格子模様テクスチャの作成
void BaseTex::CreateTextureData() {
	//テクスチャデータの作成
	unsigned int rowByte = _pixelWidth * _pixelSize; //1行のバイト数
	unsigned int textureByte = rowByte * _pixelHeight; //テクスチャのバイト数 
	unsigned int dividePixel = _pixelWidth / _divideNum; //格子模様の1マスのピクセル数

	std::vector<unsigned char> textureData(textureByte); //テクスチャデータの配列
	auto data = textureData.begin(); //配列の先頭アドレス
	bool isWhite = true; //白黒の切り替えフラグ
	for (size_t y = 0; y < _pixelHeight; ++y){
		for (size_t x = 0; x < _pixelWidth; ++x) {
			isWhite = ((y / dividePixel) + (x / dividePixel)) % 2 == 0; //白黒の切り替え
			int idx = (y) * rowByte + (x) * _pixelSize;
			textureData[idx + 0] = isWhite ? 255 : 0;	//R
			textureData[idx + 1] = isWhite ? 255 : 0;	//G
			textureData[idx + 2] = isWhite ? 255 : 0;	//B
			textureData[idx + 3] = 255;					//A
		}
	}

	CreateTextureBuffer(_pixelWidth, _pixelHeight);

	result = _textureBuffer->WriteToSubresource(0, nullptr, textureData.data(), rowByte, textureByte);
	
}

void BaseTex::LoadTextureData() {
	result = CoInitializeEx(0, COINIT_MULTITHREADED);

	auto ext = GetFileExtension(_texPath);
	if (ext == L"png" || ext == L"jpg" || ext == L"jpeg")
	{
		// ファイルを読み込む
		result = LoadFromWICFile(_texPath.c_str(), WIC_FLAGS_NONE, &metaData, scratchImage);
		if(FAILED(result)) {
			const std::string msg = "[" + WideToUtf8(_texPath) + "]LoadFromWICFile failed\n";
			OutputDebugStringA(msg.c_str());
		}
	}
	else if (ext == L"tga")
	{
		result = LoadFromTGAFile(_texPath.c_str(), &metaData, scratchImage);
	}
	else
	{
		assert(0);
	}

	if(FAILED(result)) {
		std::string msg = "LoadTextureData failed path: " + std::string(_texPath.begin(), _texPath.end()) + "\n";
		OutputDebugStringA(msg.c_str());
		assert(0);
	}

	auto img = scratchImage.GetImage(0, 0, 0);

	CreateLoadTextureBuffer();
	
	result = _textureBuffer->WriteToSubresource(0, nullptr, img->pixels, img->rowPitch, img->slicePitch);

}



void BaseTex::CreateLoadTextureBuffer() {
	//ヒープの設定
	auto heapProp = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_CUSTOM);
	heapProp.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_WRITE_BACK;
	heapProp.MemoryPoolPreference = D3D12_MEMORY_POOL_L0;
	heapProp.CreationNodeMask = 0;
	heapProp.VisibleNodeMask = 0;

   if (metaData.dimension != TEX_DIMENSION_TEXTURE2D) {
		assert(0);
	}

	//バッファー設定
   D3D12_RESOURCE_DESC resDesc = {};
   resDesc.Width = metaData.width;
   resDesc.Height = metaData.height;
   resDesc.MipLevels = metaData.mipLevels;
   resDesc.Format = metaData.format; 
   resDesc.Flags = D3D12_RESOURCE_FLAG_NONE;
   resDesc.DepthOrArraySize = metaData.arraySize;
   resDesc.SampleDesc.Count = 1;
   resDesc.SampleDesc.Quality = 1;
   resDesc.Dimension = static_cast<D3D12_RESOURCE_DIMENSION>(metaData.dimension);
	//バッファー作成
	result = g_app->GetDevice()->CreateCommittedResource(
		&heapProp, D3D12_HEAP_FLAG_NONE, &resDesc,
		D3D12_RESOURCE_STATE_COPY_DEST, nullptr,
		IID_PPV_ARGS(&_textureBuffer));

	if (FAILED(result)) {
		HRESULT reason = g_app->GetDevice()->GetDeviceRemovedReason();
		char buf[128];
		sprintf_s(buf, "CreateCommittedResource failed: 0x%08X, removed reason: 0x%08X\n", result, reason);
		OutputDebugStringA(buf);
		assert(0);
	}
}

void BaseTex::CreateTextureBuffer(size_t width, size_t height) {
	//ヒープの設定
	auto heapProp = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_CUSTOM);
	heapProp.CPUPageProperty = D3D12_CPU_PAGE_PROPERTY_WRITE_BACK;
	heapProp.MemoryPoolPreference = D3D12_MEMORY_POOL_L0;
	heapProp.CreationNodeMask = 0;
	heapProp.VisibleNodeMask = 0;
	//バッファー設定
	auto resDesc = CD3DX12_RESOURCE_DESC::Tex2D(DXGI_FORMAT_R8G8B8A8_UNORM, width, height);
	//バッファー作成
	result = g_app->GetDevice()->CreateCommittedResource(
		&heapProp, D3D12_HEAP_FLAG_NONE, &resDesc,
		D3D12_RESOURCE_STATE_COPY_DEST, nullptr,
		IID_PPV_ARGS(&_textureBuffer));

	if (FAILED(result)) {
		assert(0);
	}
}

void BaseTex::CreateSRVDesc() {
	_srvDesc = {};
	auto desc = _textureBuffer->GetDesc();
	// SRVの作成
	_srvDesc.Shader4ComponentMapping = D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;
	_srvDesc.Format = desc.Format;
	if (desc.DepthOrArraySize == 1) {
		_srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
		_srvDesc.Texture2D.MostDetailedMip = 0;
		_srvDesc.Texture2D.MipLevels = desc.MipLevels;
		_srvDesc.Texture2D.PlaneSlice = 0;
		_srvDesc.Texture2D.ResourceMinLODClamp = 0.0f;
	}
	else {
		_srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2DARRAY;
		_srvDesc.Texture2DArray.MostDetailedMip = 0;
		_srvDesc.Texture2DArray.MipLevels = desc.MipLevels;
		_srvDesc.Texture2DArray.ArraySize = desc.DepthOrArraySize;
		_srvDesc.Texture2DArray.FirstArraySlice = 0;
		_srvDesc.Texture2DArray.PlaneSlice = 0;
		_srvDesc.Texture2DArray.ResourceMinLODClamp = 0.0f;

	}
}













