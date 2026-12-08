#include "Cube.h"
#include "BaseTex.h"
#include "Application.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"
#include "common/ResourceTable.h"
#include "common/TransformString.h"

HRESULT Cube::result = S_OK;

Cube::Cube() : Actor()
{
	Init();
}

Cube::~Cube() {
}

void Cube::Init() {
	CreateVertexView();
	CreateIndexView();
	CreateWorldView();

	_movePos = { 0.0f, 2.0f, 0.0f };

  _texture = std::make_unique<BaseTex>(TransformString::Utf8ToWide(PathMap::GetPath("img1.png")));
	DescriptorHeapInit();
}

void Cube::Update() {
	_angle += 0.01f;
	*_worldBuffer->GetPtr<XMMATRIX>() = XMMatrixRotationY(_angle) * XMMatrixTranslation(_movePos.x, _movePos.y, _movePos.z);

}

void Cube::Draw() {
	//座標変換の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
	//キューブの描画
  //頂点バッファビューの設定
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());
	//インデックスバッファビューの設定
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());
	//テクスチャの設定
	auto srvHeap = _descriptorHeap->GetDescriptorHeap();
	g_app->GetCmdList()->SetDescriptorHeaps(1, &srvHeap);
	g_app->GetCmdList()->SetGraphicsRootDescriptorTable(4, _descriptorHeap->GetDescriptorHandles()[0]->_gpuHandle);
	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);

}

void Cube::CreateVertexView() {
	//頂点座標の設定 [キューブ]
   BaseVertex cubeVertices[] = {
		//前面
		{{-1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}},	// 左上
		{{-1.0f, -1.0f, 1.0f}, {0.0f, 1.0f}},	// 左下
		{{1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}},		// 右上
		{{1.0f, -1.0f, 1.0f}, {1.0f, 1.0f}},	// 右下
		//背面
		{{-1.0f, 1.0f, -1.0f}, {1.0f, 0.0f}},	// 左上
		{{-1.0f, -1.0f, -1.0f}, {1.0f, 1.0f}},	// 左下
		{{1.0f, 1.0f, -1.0f}, {0.0f, 0.0f}},	// 右上
		{{1.0f, -1.0f, -1.0f}, {0.0f, 1.0f}},	// 右下
		//上面
		{{-1.0f, 1.0f, -1.0f}, {0.0f, 1.0f}},	// 左上
		{{-1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}},	// 左下
		{{1.0f, 1.0f, -1.0f}, {1.0f, 1.0f}},	// 右上
		{{1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}},		// 右下
		//底面
		{{-1.0f, -1.0f, -1.0f}, {1.0f, 1.0f}},	// 左上
		{{-1.0f, -1.0f, 1.0f}, {1.0f, 0.0f}},	// 左下
		{{1.0f, -1.0f, -1.0f}, {0.0f, 1.0f}},	// 右上
		{{1.0f, -1.0f, 1.0f}, {0.0f, 0.0f}},	// 右下
		//左面
		{{-1.0f, 1.0f, -1.0f}, {1.0f, 0.0f}},	// 左上
		{{-1.0f, -1.0f, -1.0f}, {1.0f, 1.0f}},	// 左下
		{{-1.0f, 1.0f, 1.0f}, {0.0f, 0.0f}},	// 右上
		{{-1.0f, -1.0f, 1.0f}, {0.0f, 1.0f}},	// 右下
		//右面
		{{1.0f, 1.0f, -1.0f}, {0.0f, 0.0f}},	// 左上
		{{1.0f, -1.0f, -1.0f}, {0.0f, 1.0f}},	// 左下
		{{1.0f, 1.0f, 1.0f}, {1.0f, 0.0f}},		// 右上
		{{1.0f, -1.0f, 1.0f}, {1.0f, 1.0f}},	// 右下
	};

   _vertexBuffer = std::make_unique<VertexBuffer>(sizeof(cubeVertices), sizeof(BaseVertex), cubeVertices);

   _boundingBox.Center = XMFLOAT3{ 0.0f, 0.0f, 0.0f };
   _boundingBox.Extents = XMFLOAT3{ 1.0f, 1.0f, 1.0f };

}

void Cube::CreateIndexView() {
	//インデックスの設定
	unsigned short cubeIndices[] = {
		0, 1, 2, 1, 3, 2, //前面
		4, 5, 6, 5, 7, 6, //背面
		8, 9, 10, 9, 11, 10, //上面
		12, 13, 14, 13, 15, 14, //底面
		16, 17, 18, 17, 19, 18, //左面
		20, 21, 22, 21, 23, 22, //右面
	};

	_indexBuffer = std::make_unique<IndexBuffer>(sizeof(cubeIndices), cubeIndices, DXGI_FORMAT_R16_UINT);
}

void Cube::CreateWorldView() {
	XMMATRIX matrix = XMMatrixIdentity();

	_worldBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX), &matrix);
}

void Cube::DescriptorHeapInit() {
	_descriptorHeap = std::make_unique<DescriptorHeap>(_descriptorHeapNum);
	auto handle = _descriptorHeap->Register(_texture.get());
}