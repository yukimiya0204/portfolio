#pragma once

#include "AssimpLoader.h"

#include "Common/struct.h"


#include <chrono>
#include <vector>
#include <string>
#include <directXmath.h>
#include <d3dx12.h>
#include <wrl.h>

using namespace DirectX;
using Microsoft::WRL::ComPtr;

class VertexBuffer;
class IndexBuffer;
class ConstantBuffer;
class DescriptorHeap;
class BaseTex;

class FBXModel
{
private:
	static HRESULT result;

	std::unique_ptr<DescriptorHeap> _descriptorHeap;
	UINT _descriptorHeapNum = 512;

	XMFLOAT3 _position{ 3.0f, 0.0f, 0.0f };
	float _verticalSpeed = 0.0f;
	
	std::chrono::steady_clock::time_point _previousUpdate = std::chrono::steady_clock::now();
	
	std::vector<Mesh> meshes; // FBXメッシュの配列
	std::vector<Vertex> vertices; // FBX頂点の配列
	std::vector<unsigned int> indices; // FBXインデックスの配列	
	std::vector<BaseTex*> _textures; // テクスチャの配列

	std::vector<Bone> _bones;
	std::unordered_map<std::string, uint32_t> _boneMap;
	AnimationClip _clip;
	float _animTime = 0.0f;

	std::unique_ptr<ConstantBuffer> _bonePaletteBuffer;

	std::vector<VertexBuffer*> _vertexBuffers; // 頂点バッファ
	std::vector<IndexBuffer*> _indexBuffers; // インデックスバッファ
	std::unique_ptr<ConstantBuffer> _worldBuffer; // ワールド変換用の定数バッファ


	//FBXデータのロード関数
	void LoadFBXData();

	//Actorクラスの仮想関数のオーバーライド
	HRESULT CreateVertexView() ;
	HRESULT CreateIndexView() ;
	void CreateWorldView() ;
	void DescriptorHeapInit();

	void UpdateAnimation(float deltaTime);
	void BuildPalette(SkinningPalette& outPalette);

public: 
	FBXModel();
	~FBXModel();
	void Init() ;
	void Update(float cameraYaw);
	void Draw() ;
	const XMFLOAT3& GetPosition() const { return _position; }
};