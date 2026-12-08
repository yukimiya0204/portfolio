#pragma once

#include <d3dx12.h>

using Microsoft::WRL::ComPtr;

class IndexBuffer
{
private:

	bool isInitialized = false;

	ComPtr<ID3D12Resource> _indexBuffer = nullptr;
	D3D12_INDEX_BUFFER_VIEW _ibView = {};
	UINT _indexCount = 0;
	UINT _stride = 0;

	IndexBuffer(const IndexBuffer&) = delete;
	void operator = (const IndexBuffer&) = delete;

public:
	IndexBuffer(size_t size, const void* data, DXGI_FORMAT format);
	void Initialize(size_t size, const void* data, DXGI_FORMAT format);
	void CreateIndexView(size_t size, const void* data, DXGI_FORMAT format);
	const D3D12_INDEX_BUFFER_VIEW& GetIndexBufferView() const { return _ibView; }
	UINT GetIndexCount() const { return _indexCount; }
	bool isInit() const { return isInitialized; }
};