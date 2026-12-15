#pragma once

#include <d3dx12.h>

using Microsoft::WRL::ComPtr;

class BaseTex;
class ColorTex;

class DescriptorHandle
{
public:
	DescriptorHandle() = default;
	D3D12_CPU_DESCRIPTOR_HANDLE _cpuHandle;
	D3D12_GPU_DESCRIPTOR_HANDLE _gpuHandle;
};

class DescriptorHeap
{
private:
	static HRESULT result;
	ComPtr<ID3D12DescriptorHeap> _descriptorHeap;
	std::vector<DescriptorHandle*> _descriptorHandles;
	UINT _incrementSize = 0;
	UINT _numDescriptors = 0;
	UINT _initDescriptors = 0;
	UINT _maxDescriptors = 512; // 最大ディスクリプタ数
	bool isInitialized = false;

public:
	DescriptorHeap(UINT initDescriptors = 0);
	~DescriptorHeap();
	void Init();
	ID3D12DescriptorHeap* GetDescriptorHeap() { return _descriptorHeap.Get(); }
	std::vector<DescriptorHandle*>& GetDescriptorHandles() { return _descriptorHandles; }
	DescriptorHandle* Register(BaseTex* texture);
	DescriptorHandle* Register(ColorTex* texture);
	DescriptorHandle* Allocate();
};

