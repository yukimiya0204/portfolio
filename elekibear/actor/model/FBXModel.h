#pragma once

#include "AssimpLoader.h"
#include "common/ResourceTable.h"

#include "Common/struct.h"

#include <chrono>
#include <vector>
#include <string>
#include <directXmath.h>
#include <DirectXCollision.h>
#include <d3dx12.h>
#include <wrl.h>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

class VertexBuffer;
class IndexBuffer;
class ConstantBuffer;
class DescriptorHeap;
class BaseTex;
class Animator;

class FBXModel
{
private:
	static HRESULT result;
protected:
	XMFLOAT3 _position;
	float _modelYawOffset = XM_PI; // モデルの初期向きのオフセット
	float _verticalSpeed = 0.0f;

	std::unique_ptr<DescriptorHeap> _descriptorHeap;
	UINT _descriptorHeapNum = 512;

	std::vector<VertexBuffer*> _vertexBuffers; // 頂点バッファ
	std::vector<IndexBuffer*> _indexBuffers; // インデックスバッファ
	std::unique_ptr<ConstantBuffer> _worldBuffer; // ワールド変換用の定数バッファ
	std::unique_ptr<ConstantBuffer> _bonePaletteBuffer; // ボーン行列用の定数バッファ
	
	std::chrono::steady_clock::time_point _previousUpdate = std::chrono::steady_clock::now();

	std::vector<BaseTex*> _textures; // テクスチャの配列

	ModelData _modelData;
	Clip _clipStand;
	std::unique_ptr<Animator> _animator;
	BoundingBox _boundingBox;


	//Actorクラスの仮想関数のオーバーライド
	HRESULT CreateVertexView();
	HRESULT CreateIndexView();
	void CreateWorldView();
	void DescriptorHeapInit();
	void CreateBoundingBox();

	float WrapAngle(float angle);

public: 
	FBXModel();
	~FBXModel();
    virtual void Init(FileMap::Enemy character);
	virtual void Update(float cameraYaw);
	virtual void Draw();
	const XMFLOAT3& GetPosition() const { return _position; }
	const BoundingBox& GetBoundingBox() const { return _boundingBox; }
};