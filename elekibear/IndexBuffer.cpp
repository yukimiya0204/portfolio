#include "IndexBuffer.h"

#include "Application.h"

IndexBuffer::IndexBuffer(size_t size, const void* data, DXGI_FORMAT format) {
	Initialize(size, data, format);
}

void IndexBuffer::Initialize(size_t size, const void* data, DXGI_FORMAT format) {
	if (!isInitialized) {
		CreateIndexView(size, data, format);
	}
}	

void IndexBuffer::CreateIndexView(size_t size, const void* data, DXGI_FORMAT format) {
	if (size == 0 || data == nullptr) return;

	if (format == DXGI_FORMAT_R16_UINT) _stride = 2;
	if (format == DXGI_FORMAT_R32_UINT) _stride = 4;
	if (size % _stride != 0) { 
		OutputDebugStringA("Index buffer size is not a multiple of the stride.\n");
		return; }

	// ヒープ
	auto heapProp = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	// インデックスバッファの設定
	auto resDesc = CD3DX12_RESOURCE_DESC::Buffer(size);
	// インデックスバッファの生成
	HRESULT result = g_app->GetDevice()->CreateCommittedResource(
		&heapProp, D3D12_HEAP_FLAG_NONE, &resDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
		IID_PPV_ARGS(&_indexBuffer));
	if (FAILED(result)) {
		OutputDebugStringA("Failed to create index buffer.");
		return;
	}

	// コピー
	unsigned char* indexMap = nullptr;
	result = _indexBuffer->Map(0, nullptr, (void**)&indexMap);
	if (FAILED(result)) {
		OutputDebugStringA("Failed to map index buffer.");
		return;
	}
	std::copy(static_cast<const unsigned char*>(data), static_cast<const unsigned char*>(data) + size, indexMap);
	_indexBuffer->Unmap(0, nullptr);

	// インデックスバッファビューの作成
	_ibView.BufferLocation = _indexBuffer->GetGPUVirtualAddress();
	_ibView.SizeInBytes = static_cast<UINT>(size);
	_ibView.Format = format;
	_indexCount = static_cast<UINT>(size / _stride);

	isInitialized = true;
}