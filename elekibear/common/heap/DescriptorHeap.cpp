#include "DescriptorHeap.h"
#include "Application.h"
#include "BaseTex.h"
#include "ColorTex.h"

#include <algorithm>

HRESULT DescriptorHeap::result = S_OK;

DescriptorHeap::DescriptorHeap(UINT initDescriptors) : _initDescriptors(initDescriptors) {
}

DescriptorHeap::~DescriptorHeap() {
	for (auto* h : _descriptorHandles) delete h;
	_descriptorHandles.clear();
}

void DescriptorHeap::Init() {
	if (isInitialized) return;
	_incrementSize = g_app->GetDevice()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
	
	_initDescriptors = std::clamp(_initDescriptors, 1u, _maxDescriptors);

	
	_descriptorHandles.reserve(_initDescriptors); 
	_descriptorHandles.clear();

	D3D12_DESCRIPTOR_HEAP_DESC heapDesc = {};
	heapDesc.NumDescriptors = _initDescriptors;
	heapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV;
	heapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE;
	heapDesc.NodeMask = 0;

	result = g_app->GetDevice()->CreateDescriptorHeap(
		&heapDesc, 
		IID_PPV_ARGS(&_descriptorHeap));

	if (FAILED(result)) {
		assert(0);
	}

	_incrementSize = g_app->GetDevice()->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);

	isInitialized = true;
}

DescriptorHandle* DescriptorHeap::Register(BaseTex* texture) {
	if(!isInitialized) {
		Init();
	}

	if (_numDescriptors >= _initDescriptors) {
		return nullptr;
	}

	DescriptorHandle* handle = new DescriptorHandle();

	handle->_cpuHandle = _descriptorHeap->GetCPUDescriptorHandleForHeapStart();
	handle->_gpuHandle = _descriptorHeap->GetGPUDescriptorHandleForHeapStart();

	handle->_cpuHandle.ptr += _numDescriptors * _incrementSize;
	handle->_gpuHandle.ptr += _numDescriptors * _incrementSize;

	_descriptorHandles.push_back(handle);
	_numDescriptors++;

	D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = texture->GetSrvDesc();
	if(srvDesc.ViewDimension == D3D12_SRV_DIMENSION_UNKNOWN)
	{
		assert(0);
	}
	g_app->GetDevice()->CreateShaderResourceView(
		texture->GetTextureBuffer().Get(),
		&srvDesc,
		handle->_cpuHandle);

	return handle;
}

DescriptorHandle* DescriptorHeap::Register(ColorTex* texture) {
	if (!isInitialized) {
		Init();
	}

	if (_numDescriptors >= _initDescriptors) {
		return nullptr;
	}

	DescriptorHandle* handle = new DescriptorHandle();

	handle->_cpuHandle = _descriptorHeap->GetCPUDescriptorHandleForHeapStart();
	handle->_gpuHandle = _descriptorHeap->GetGPUDescriptorHandleForHeapStart();

	handle->_cpuHandle.ptr += _numDescriptors * _incrementSize;
	handle->_gpuHandle.ptr += _numDescriptors * _incrementSize;

	_descriptorHandles.push_back(handle);
	_numDescriptors++;

	D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc = texture->GetSrvDesc();
	g_app->GetDevice()->CreateShaderResourceView(
		texture->GetTextureBuffer().Get(),
		&srvDesc,
		handle->_cpuHandle);

	return handle;
}

DescriptorHandle* DescriptorHeap::Allocate() {
	if (!isInitialized) {
		Init();
	}
	if (_numDescriptors >= _initDescriptors) {
		return nullptr;
	}

	DescriptorHandle* handle = new DescriptorHandle();
	handle->_cpuHandle = _descriptorHeap->GetCPUDescriptorHandleForHeapStart();
	handle->_gpuHandle = _descriptorHeap->GetGPUDescriptorHandleForHeapStart();
	
	handle->_cpuHandle.ptr += _numDescriptors * _incrementSize;
	handle->_gpuHandle.ptr += _numDescriptors * _incrementSize;
	
	_descriptorHandles.push_back(handle);
	_numDescriptors++;
	
	return handle;
}




