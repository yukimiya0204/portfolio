#include "AvatorUI.h"

#include "Application.h"
#include "Pipeline.h"
#include "TransformString.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "DescriptorHeap.h"
#include "BaseTex.h"
#include "BackGroundUI.h"

AvatorUI::AvatorUI(int index, std::string fileName, BackGroundUI* backGroundUI)
	:_index(index), _fileName(fileName), _backGroundUI(backGroundUI) {
}

AvatorUI::~AvatorUI() {
}


void AvatorUI::Init() {
	//頂点バッファの作成
	result = CreateVertexView();
	//インデックスバッファの作成
	result = UI::CreateIndexView();

	_texture = std::make_unique<BaseTex>(TransformString::Utf8ToWide(PathMap::GetPath(_fileName)));
	_texture->Init();
	UI::DescriptorHeapInit();
}

void AvatorUI::Update() {
	if (!g_app->GetIsScreenResized()) return;
	float windowWidth = g_app->GetWindowWidth();
	float windowHeight = g_app->GetWindowHeight();

	//avator
	avatorSize = { windowWidth / 16.0f, windowHeight / 8.0f };

	avatorRect.left = windowWidth / 2.0f + (_backGroundUI->GetBackGroundSize().x - avatorSize.x) - _backGroundUI->GetOffsetX() + _backGroundUI->GetMoveX() * _index;
	avatorRect.top = (windowHeight * 4.0f / 5.0f) + (_backGroundUI->GetBackGroundSize().y - avatorSize.y);
	avatorRect.right = avatorRect.left + avatorSize.x;
	avatorRect.bottom = avatorRect.top + avatorSize.y;

	//頂点データの定義
	BaseVertexColor vertices[] = {
		{ {static_cast<float>(avatorRect.left), static_cast<float>(avatorRect.top), 0.0f}, {0.0f, 0.0f} },		// 左上
		{ {static_cast<float>(avatorRect.left), static_cast<float>(avatorRect.bottom), 0.0f}, {0.0f, 1.0f}},	// 左下
		{ {static_cast<float>(avatorRect.right), static_cast<float>(avatorRect.top), 0.0f}, {1.0f, 0.0f}},		// 右上
		{ {static_cast<float>(avatorRect.right), static_cast<float>(avatorRect.bottom), 0.0f}, {1.0f, 1.0f}}	// 右下
	};
	_vertexBuffer.get()->UpdateBuffer(vertices, sizeof(vertices));
}

void AvatorUI::Draw() {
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

void AvatorUI::Terminate() {
}

HRESULT AvatorUI::CreateVertexView() {

	float windowWidth = g_app->GetWindowWidth();
	float windowHeight = g_app->GetWindowHeight();

	//avator
	avatorSize = { windowWidth / 16.0f, windowHeight / 8.0f };

	avatorRect.left = windowWidth / 2.0f + (_backGroundUI->GetBackGroundSize().x - avatorSize.x) - _backGroundUI->GetOffsetX() + _backGroundUI->GetMoveX() * _index;
	avatorRect.top = (windowHeight * 4.0f / 5.0f) + (_backGroundUI->GetBackGroundSize().y - avatorSize.y);
	avatorRect.right = avatorRect.left + avatorSize.x;
	avatorRect.bottom = avatorRect.top + avatorSize.y;

	//頂点データの定義
	BaseVertexColor vertices[] = {
		{ {static_cast<float>(avatorRect.left), static_cast<float>(avatorRect.top), 0.0f}, {0.0f, 0.0f} },		// 左上
		{ {static_cast<float>(avatorRect.left), static_cast<float>(avatorRect.bottom), 0.0f}, {0.0f, 1.0f}},	// 左下
		{ {static_cast<float>(avatorRect.right), static_cast<float>(avatorRect.top), 0.0f}, {1.0f, 0.0f}},		// 右上
		{ {static_cast<float>(avatorRect.right), static_cast<float>(avatorRect.bottom), 0.0f}, {1.0f, 1.0f}}	// 右下
	};
	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertexColor), vertices, true);
	return result;
}



