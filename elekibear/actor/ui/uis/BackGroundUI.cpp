#include "BackGroundUI.h"

#include "Application.h"
#include "Pipeline.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"

BackGroundUI::BackGroundUI(int index)
	: _index(index) {
}	

BackGroundUI::~BackGroundUI() {
}


void BackGroundUI::Init() {
	//頂点バッファの作成
	result = CreateVertexView();
	//インデックスバッファの作成
	result = CreateIndexView();
}

void BackGroundUI::Update() {
	if (!g_app->GetIsScreenResized()) return;
	float windowWidth = g_app->GetWindowWidth();
	float windowHeight = g_app->GetWindowHeight();
	// backGroud
	backGroundSize = { windowWidth / 8.0f, windowHeight / 10.0f };

	offsetX = windowWidth / 10.0f;
	moveX = backGroundSize.x + windowWidth / 40.0f;

	backGroundRect.left = (windowWidth / 2.0f - offsetX) + moveX * _index;
	backGroundRect.top = (windowHeight * 5.0f / 6.0f);
	backGroundRect.right = (backGroundRect.left + backGroundSize.x);
	backGroundRect.bottom = (backGroundRect.top + backGroundSize.y);

	//頂点データの定義
	BaseVertexColor vertices[] = {
		{ {static_cast<float>(backGroundRect.left), static_cast<float>(backGroundRect.top), 0.0f}, {0.0f, 0.0f}, {color } },		// 左上
		{ {static_cast<float>(backGroundRect.left), static_cast<float>(backGroundRect.bottom), 0.0f}, {0.0f, 1.0f}, {color } },	// 左下
		{ {static_cast<float>(backGroundRect.right), static_cast<float>(backGroundRect.top), 0.0f}, {1.0f, 0.0f}, {color } },		// 右上
		{ {static_cast<float>(backGroundRect.right), static_cast<float>(backGroundRect.bottom), 0.0f}, {1.0f, 1.0f}, {color } }	// 右下
	};

	_vertexBuffer.get()->UpdateBuffer(vertices, sizeof(vertices));
}

void BackGroundUI::Draw() {
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());
	//インデックスバッファビューの設定
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());
	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);
}

void BackGroundUI::Terminate() {
}

HRESULT BackGroundUI::CreateVertexView() {
	float windowWidth = g_app->GetWindowWidth();
	float windowHeight = g_app->GetWindowHeight();
	// backGroud
	backGroundSize = { windowWidth / 8.0f, windowHeight / 10.0f };

	offsetX = windowWidth / 10.0f;
	moveX = backGroundSize.x + windowWidth / 40.0f;

	backGroundRect.left = (windowWidth / 2.0f - offsetX) + moveX * _index;
	backGroundRect.top = (windowHeight * 5.0f / 6.0f);
	backGroundRect.right = (backGroundRect.left + backGroundSize.x);
	backGroundRect.bottom = (backGroundRect.top + backGroundSize.y);

	//頂点データの定義
	BaseVertexColor vertices[] = {
		{ {static_cast<float>(backGroundRect.left), static_cast<float>(backGroundRect.top), 0.0f}, {0.0f, 0.0f}, {color } },		// 左上
		{ {static_cast<float>(backGroundRect.left), static_cast<float>(backGroundRect.bottom), 0.0f}, {0.0f, 1.0f}, {color } },	// 左下
		{ {static_cast<float>(backGroundRect.right), static_cast<float>(backGroundRect.top), 0.0f}, {1.0f, 0.0f}, {color } },		// 右上
		{ {static_cast<float>(backGroundRect.right), static_cast<float>(backGroundRect.bottom), 0.0f}, {1.0f, 1.0f}, {color } }	// 右下
	};
	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertexColor), vertices, true);
	return result;
}

HRESULT BackGroundUI::CreateIndexView() {
	//インデックスデータの定義
	unsigned short indices[] = {
		0, 1, 2, // 三角形1
		2, 1, 3  // 三角形2
	};
	_indexBuffer = std::make_unique<IndexBuffer>(sizeof(indices), indices, DXGI_FORMAT_R16_UINT);
	return result;
}


