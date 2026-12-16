#include "UI.h"

#include "Application.h"
#include "Pipeline.h"
#include "BaseTex.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "DescriptorHeap.h"

HRESULT UI::result = S_OK;

UI::UI() {
}

UI::~UI() {

}

void UI::Init() {
	//頂点バッファの作成
	result = CreateVertexView();
	//インデックスバッファの作成
	result = CreateIndexView();
}

void UI::Update() {
}

void UI::Draw() {
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());

	//インデックスバッファビューの設定
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());
	//テクスチャ
	auto srvHeap = _descriptorHeap->GetDescriptorHeap();
	g_app->GetCmdList()->SetDescriptorHeaps(1, &srvHeap);
	g_app->GetCmdList()->SetGraphicsRootDescriptorTable(4, _descriptorHeap->GetDescriptorHandles()[0]->_gpuHandle);
	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);
}

void UI::Terminate() {

}

HRESULT UI::CreateVertexView() {
	//頂点データの定義
	BaseVertex vertices[] = {
		{ {100.0f, 100.0f, 0.0f}, {0.0f, 0.0f} },		// 左上
		{ {100.0f, 200.0f, 0.0f}, {0.0f, 1.0f} },	// 左下
		{ {200.0f, 100.0f, 0.0f}, {1.0f, 0.0f} },		// 右上
		{ {200.0f, 200.0f, 0.0f}, {1.0f, 1.0f} }		// 右下
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertex), vertices);
	return result;
}



HRESULT UI::CreateIndexView() {
	//インデックスデータの定義
	unsigned short UIIndices[] = {
		0, 1, 2, 1, 3, 2
	};

	_indexBuffer = std::make_unique<IndexBuffer>(sizeof(UIIndices), UIIndices, DXGI_FORMAT_R16_UINT);
	return result;
}

void UI::DescriptorHeapInit() {
	_descriptorHeap = std::make_unique<DescriptorHeap>(1);
	_descriptorHeap->Init();
	_descriptorHeap->Register(_texture.get());
}

void UI::Update_Rect() {

}

std::vector<BaseVertex> UI::Update_Vertex()
{

}