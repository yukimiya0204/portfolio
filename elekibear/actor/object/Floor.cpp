#include "Floor.h"
#include "ColorTex.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"
#include "common/ResourceTable.h"
#include "common/TransformString.h"
#include "CollisionManager.h"

#include "Application.h"

HRESULT Floor::result = S_OK;

Floor::Floor() : Actor()
{
}

Floor::~Floor() {
}

void Floor::Init() {
	CreateVertexView();
	CreateIndexView();
	CreateWorldView();

    _texture = std::make_unique<BaseTex>(TransformString::Utf8ToWide(PathMap::GetPath("galvanized-steel01.jpg")));
   _texture->Init();
	DescriptorHeapInit();
}

void Floor::Update(){
}

void Floor::Draw() {
	//座標変換の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
	//床
	 //頂点バッファビューの設定
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());
	//インデックスバッファビューの設定
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());
	//テクスチャの設定
	auto whiteSrvHeap = _descriptorHeap->GetDescriptorHeap();
	g_app->GetCmdList()->SetDescriptorHeaps(1, &whiteSrvHeap);
	g_app->GetCmdList()->SetGraphicsRootDescriptorTable(4, _descriptorHeap->GetDescriptorHandles()[0]->_gpuHandle);

	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);
}

void Floor::CreateVertexView()  {
	//頂点座標の設定 [床]
	BaseVertex floorVertices[] = {
		//前面
		{{-1000.0f, 0.0f, 2000.0f}, {0.0f, 0.0f}},	// 左上
		{{-1000.0f, 0.0f, -1000.0f}, {0.0f, 1.0f}},	// 左下
		{{1000.0f, 0.0f, 2000.0f}, {1.0f, 0.0f}},	// 右上
		{{1000.0f, 0.0f, -1000.0f}, {1.0f, 1.0f}},	// 右下
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(floorVertices), sizeof(BaseVertex), floorVertices);
	
	_boundingBox.Center = XMFLOAT3(0.0f, -500.0f, 500.0f); 
	_boundingBox.Extents = XMFLOAT3(1000.0f, 500.0f, 1500.0f);
}

void Floor::CreateIndexView()  {
	unsigned int floorIndices[] = {
		0, 1, 2, 1, 3, 2 //床
	};

	_indexBuffer = std::make_unique<IndexBuffer>(sizeof(floorIndices), floorIndices, DXGI_FORMAT_R32_UINT);
}

void Floor::CreateWorldView()  {
	XMMATRIX matrix = XMMatrixIdentity();
	_worldBuffer = std::make_unique<ConstantBuffer>(sizeof(matrix), &matrix);
}

void Floor::DescriptorHeapInit() {
	_descriptorHeap = std::make_unique<DescriptorHeap>(_descriptorHeapNum);
    _descriptorHeap->Init();
	auto handle = _descriptorHeap->Register(_texture.get());
}