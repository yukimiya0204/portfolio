#pragma once

#include <d3dx12.h>

using Microsoft::WRL::ComPtr;

class ConstantBuffer {
private:
	bool isInitialized = false;
	ComPtr<ID3D12Resource> _constantBuffer;
	D3D12_CONSTANT_BUFFER_VIEW_DESC _cbvDesc;

	void* mappedPtr = nullptr;


public:
	ConstantBuffer(size_t size, const void* data);
	~ConstantBuffer();
	void Initialize(size_t size, const void* data);
	void CreateConstantBufferView(size_t size, const void* data);

	ID3D12Resource* GetResource() const { return _constantBuffer.Get(); }
	D3D12_GPU_VIRTUAL_ADDRESS GetGPUAddress() const { return _constantBuffer->GetGPUVirtualAddress(); }
	const D3D12_CONSTANT_BUFFER_VIEW_DESC& GetCBVDesc() const { return _cbvDesc; }	
	void* GetPtr() const { return mappedPtr; }
	template<typename T>
	T* GetPtr() const { return static_cast<T*>(mappedPtr); }
	bool isInitializedSuccessfully() const { return isInitialized; }
};
