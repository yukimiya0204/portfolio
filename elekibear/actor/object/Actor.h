#pragma once

#include "common/struct.h"


#include <DirectXMath.h>
#include <DirectXCollision.h>
#include <d3d12.h>
#include <wrl.h>
#include <d3dx12.h>
#include <memory>

#pragma comment(lib, "d3d12.lib")

class BaseTex;
class ColorTex;
class VertexBuffer;
class IndexBuffer;
class ConstantBuffer;
class DescriptorHeap;

using namespace DirectX;
using Microsoft::WRL::ComPtr;

class Actor
{
protected:
	std::unique_ptr<BaseTex> _texture;
	std::unique_ptr<ColorTex> _colorTex;
	std::unique_ptr<DescriptorHeap> _descriptorHeap;
	UINT _descriptorHeapNum = 1;

	std::unique_ptr<VertexBuffer> _vertexBuffer;

	std::unique_ptr<IndexBuffer> _indexBuffer;

	//ワールド変換
	std::unique_ptr<ConstantBuffer> _worldBuffer;

	BoundingBox _boundingBox;

	//回転用の数値
	float _angle = 0.0f;

	virtual void CreateVertexView();
	virtual void CreateIndexView();

	virtual void CreateWorldView();
	virtual void DescriptorHeapInit();

public:
    Actor();
	~Actor();
	virtual void Init();
	virtual void Draw();
	virtual void Update();

	const BoundingBox& GetBoundingBox() { return _boundingBox; }
};
