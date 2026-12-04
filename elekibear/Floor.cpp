
#include "Floor.h"
#include "ColorTex.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"

#include "Application.h"

HRESULT Floor::result = S_OK;

Floor::Floor() : Actor()
{
	Init();
}

Floor::~Floor() {
}

void Floor::Init() {
	CreateVertexView();
	CreateIndexView();
	CreateWorldView();

	_colorTex = std::make_unique<ColorTex>(0xFFFFFFFF);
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
	auto whiteSrvHeap = _colorTex->GetSrvHeap();
	ID3D12DescriptorHeap* whiteHeaps[] = { whiteSrvHeap.Get() };
	g_app->GetCmdList()->SetDescriptorHeaps(1, whiteHeaps);
	g_app->GetCmdList()->SetGraphicsRootDescriptorTable(3, whiteSrvHeap->GetGPUDescriptorHandleForHeapStart());

	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);
}

void Floor::CreateVertexView()  {
	//頂点座標の設定 [床]
	BaseVertex floorVertices[] = {
		//前面
		{{-100.0f, 0.0f, 100.0f}, {0.0f, 0.0f}},	// 左上
		{{-100.0f, 0.0f, -100.0f}, {0.0f, 1.0f}},	// 左下
		{{100.0f, 0.0f, 100.0f}, {1.0f, 0.0f}},	// 右上
		{{100.0f, 0.0f, -100.0f}, {1.0f, 1.0f}},	// 右下
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(floorVertices), sizeof(BaseVertex), floorVertices);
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
