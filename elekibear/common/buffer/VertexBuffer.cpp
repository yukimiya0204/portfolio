#include "VertexBuffer.h"

#include "Application.h"

VertexBuffer::VertexBuffer(size_t size, size_t stride, const void* data) {
	Initialize(size, stride, data);
}

VertexBuffer::~VertexBuffer() {
	_vertexBuffer.Reset();
}

void VertexBuffer::Initialize(size_t size, size_t stride, const void* data) {
	if (!isInitialized) {
		CreateVertexView(size, stride, data);
	}
}

void VertexBuffer::CreateVertexView(size_t size, size_t stride, const void* data) {
	// ヒープ
	auto heapProp = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	// 頂点バッファの設定
	auto resDesc = CD3DX12_RESOURCE_DESC::Buffer(size);
	// 頂点バッファの生成
	HRESULT result = g_app->GetDevice()->CreateCommittedResource(
		&heapProp, D3D12_HEAP_FLAG_NONE, &resDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
		IID_PPV_ARGS(&_vertexBuffer));
	if (FAILED(result)) {
		OutputDebugStringA("Failed to create vertex buffer.");
		return;
	}
	// コピー
	unsigned char* vertMap = nullptr;
	result = _vertexBuffer->Map(0, nullptr, (void**)&vertMap);
	if (FAILED(result)) {
		OutputDebugStringA("Failed to map vertex buffer.");
		return;
	}
	std::copy(static_cast<const unsigned char*>(data), static_cast<const unsigned char*>(data) + size, vertMap);
	_vertexBuffer->Unmap(0, nullptr);

	// 頂点バッファビューの作成
	_vbView.BufferLocation = _vertexBuffer->GetGPUVirtualAddress();
	_vbView.SizeInBytes = static_cast<UINT>(size);
	_vbView.StrideInBytes = static_cast<UINT>(stride);

	isInitialized = true;
}