#include "ConstantBuffer.h"
#include "Application.h"

ConstantBuffer::ConstantBuffer(size_t size, const void* data) {
	Initialize(size, data);
}

ConstantBuffer::~ConstantBuffer() {
	_constantBuffer.Reset();
}

void ConstantBuffer::Initialize(size_t size, const void* data) {
	if (!isInitialized) {
		CreateConstantBufferView(size, data);
	}
}

void ConstantBuffer::CreateConstantBufferView(size_t size, const void* data) {
	const UINT64 alignedSize = (size + 255) & ~255; // 256バイト境界に揃える
	
	// ヒープ
	auto heapProp = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	// 定数バッファの設定
	auto resDesc = CD3DX12_RESOURCE_DESC::Buffer(alignedSize);
	// 定数バッファの生成
	HRESULT result = g_app->GetDevice()->CreateCommittedResource(
		&heapProp, D3D12_HEAP_FLAG_NONE, &resDesc,
		D3D12_RESOURCE_STATE_GENERIC_READ, nullptr,
		IID_PPV_ARGS(&_constantBuffer));
	if (FAILED(result)) {
		OutputDebugStringA("Failed to create constant buffer.");
		return;
	}

	// コピー
	result = _constantBuffer->Map(0, nullptr, &mappedPtr);
	if (FAILED(result)) {
		OutputDebugStringA("Failed to map constant buffer.");
		return;
	}
	std::copy(static_cast<const unsigned char*>(data), 
		static_cast<const unsigned char*>(data) + size, 
		static_cast<unsigned char*>(mappedPtr));

	// 定数バッファビューの作成
	_cbvDesc.BufferLocation = _constantBuffer->GetGPUVirtualAddress();
	_cbvDesc.SizeInBytes = static_cast<UINT>(alignedSize);
	isInitialized = true;
}