#pragma once

#include <d3dx12.h>

using Microsoft::WRL::ComPtr;

class Application;

class VertexBuffer
{
private:

	bool isInitialized = false;
	bool _canMapAgain = false;
	size_t _bufferSize = 0;
	unsigned char* _mappedData = nullptr;
	
	ComPtr<ID3D12Resource> _vertexBuffer = nullptr;
	D3D12_VERTEX_BUFFER_VIEW _vbView = {}; 

	VertexBuffer(const VertexBuffer&) = delete;
	void operator = (const VertexBuffer&) = delete;

public:
	VertexBuffer(size_t size, size_t stride, const void* data, bool canMapAgain = false);
	~VertexBuffer();
	void Initialize(size_t size, size_t stride, const void* data);
	void CreateVertexView(size_t size, size_t stride, const void* data);
	void CreateVertexBufferCanMap(size_t size, size_t stride, const void* data);
	void UpdateBuffer(const void* data, size_t size, size_t offset = 0);
	const D3D12_VERTEX_BUFFER_VIEW& GetVertexBufferView() const { return _vbView; }
	bool isInit() const { return isInitialized; }
};