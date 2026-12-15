#include "BarUI.h"

#include "Application.h"
#include "Pipeline.h"
#include "BackGroundUI.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"

#include <algorithm>

BarUI::BarUI(int index, float* current, float* max, bool isHp, BackGroundUI* backGroundUI)
	: _index(index), _current(current), _max(max), _isHp(isHp), _backGroundUI(backGroundUI){
}

BarUI::~BarUI() {
}

void BarUI::Init() {
	//頂点バッファの作成
	result = CreateVertexView();
	//インデックスバッファの作成
	result = CreateIndexView();
}

void BarUI::Update() {
	_percentage = std::clamp(*_current / *_max, 0.0f, 1.0f);

	float windowWidth = g_app->GetWindowWidth();
	float windowHeight = g_app->GetWindowHeight();
	XMFLOAT2 barSize = { windowWidth / 12.0f, windowHeight / 80.0f };

	if (_isHp) {
		_rect.left = (windowWidth / 2.0f - _backGroundUI->GetOffsetX()) + (_backGroundUI->GetBackGroundSize().x - barSize.x) + _backGroundUI->GetMoveX() * _index;
		_rect.top = _backGroundUI->GetBackGroundRect().top + _backGroundUI->GetBackGroundSize().y / 2.0f;
		_rect.right = _rect.left + barSize.x;
		_rect.bottom = _rect.top + barSize.y;

		_color = { 0.1f, 0.8f, 0.2f, 1.0f };
		_backGroundColor = { 0.25f, 0.25f, 0.25f, 1.0f };
	}
	else {
		const float epBarOffsetY = windowHeight / 80.0f;

		_rect.left = (windowWidth / 2.0f - _backGroundUI->GetOffsetX()) + (_backGroundUI->GetBackGroundSize().x - barSize.x) + _backGroundUI->GetMoveX() * _index;
		_rect.top = _backGroundUI->GetBackGroundRect().top + _backGroundUI->GetBackGroundSize().y / 2.0f + epBarOffsetY;
		_rect.right = _rect.left + barSize.x;
		_rect.bottom = _rect.top + barSize.y;

		_color = { 0.1f, 0.1f, 0.8f, 1.0f };
		_backGroundColor = { 0.25f, 0.25f, 0.25f, 1.0f };
	}

	//頂点データの定義
	BaseVertexColor vertices[] = {
		{{static_cast<float>(_rect.left), static_cast<float>(_rect.top), 0.0f}, {0.0f, 0.0f}, {_color}},
		{{static_cast<float>(_rect.left), static_cast<float>(_rect.bottom), 0.0f}, {0.0f, 1.0f}, {_color}},
		{{static_cast<float>(_rect.left + _percentage * barSize.x), static_cast<float>(_rect.top), 0.0f}, {1.0f, 0.0f}, {_color}},
		{{static_cast<float>(_rect.left + _percentage * barSize.x), static_cast<float>(_rect.bottom), 0.0f}, {1.0f, 1.0f}, {_color}},
		{{static_cast<float>(_rect.left + _percentage * barSize.x), static_cast<float>(_rect.top), 0.0f}, {1.0f, 0.0f}, {_backGroundColor}},
		{{static_cast<float>(_rect.left + _percentage * barSize.x), static_cast<float>(_rect.bottom), 0.0f}, {1.0f, 1.0f}, {_backGroundColor}},
		{{static_cast<float>(_rect.left + 1.0f * barSize.x), static_cast<float>(_rect.top), 0.0f}, {1.0f, 0.0f}, {_backGroundColor}},
		{{static_cast<float>(_rect.left + 1.0f * barSize.x), static_cast<float>(_rect.bottom), 0.0f}, {1.0f, 1.0f}, {_backGroundColor}}
	};

	_vertexBuffer->UpdateBuffer(vertices, sizeof(vertices));
}

void BarUI::Draw() {
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());
	//インデックスバッファビューの設定
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());
	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);
}


void BarUI::Terminate() {
}

HRESULT BarUI::CreateVertexView() {
	float windowWidth = g_app->GetWindowWidth();
	float windowHeight = g_app->GetWindowHeight();
	XMFLOAT2 barSize = { windowWidth / 12.0f, windowHeight / 80.0f };

	if (_isHp) {
		_rect.left = (windowWidth / 2.0f - _backGroundUI->GetOffsetX()) + (_backGroundUI->GetBackGroundSize().x - barSize.x) + _backGroundUI->GetMoveX() * _index;
		_rect.top = _backGroundUI->GetBackGroundRect().top + _backGroundUI->GetBackGroundSize().y / 2.0f;
		_rect.right = _rect.left + barSize.x;
		_rect.bottom = _rect.top + barSize.y;

		_color = { 0.1f, 0.8f, 0.2f, 1.0f };
		_backGroundColor = { 0.25f, 0.25f, 0.25f, 1.0f };
	}
	else {
		const float epBarOffsetY = windowHeight / 80.0f;

		_rect.left = (windowWidth / 2.0f - _backGroundUI->GetOffsetX()) + (_backGroundUI->GetBackGroundSize().x - barSize.x) + _backGroundUI->GetMoveX() * _index;
		_rect.left = (windowWidth / 2.0f - _backGroundUI->GetOffsetX()) + (_backGroundUI->GetBackGroundSize().x - barSize.x) ;
		_rect.top = _backGroundUI->GetBackGroundRect().top + _backGroundUI->GetBackGroundSize().y / 2.0f + epBarOffsetY;
		_rect.right = _rect.left + barSize.x;
		_rect.bottom = _rect.top + barSize.y;

		_color = { 0.1f, 0.1f, 0.8f, 1.0f };
		_backGroundColor = { 0.25f, 0.25f, 0.25f, 1.0f };
	}



	//頂点データの定義
	BaseVertexColor vertices[] = {
		{{static_cast<float>(_rect.left), static_cast<float>(_rect.top), 0.0f}, {0.0f, 0.0f}, {_color}},
		{{static_cast<float>(_rect.left), static_cast<float>(_rect.bottom), 0.0f}, {0.0f, 1.0f}, {_color}},
		{{static_cast<float>(_rect.left + _percentage * barSize.x), static_cast<float>(_rect.top), 0.0f}, {1.0f, 0.0f}, {_color}},
		{{static_cast<float>(_rect.left + _percentage * barSize.x), static_cast<float>(_rect.bottom), 0.0f}, {1.0f, 1.0f}, {_color}},
		{{static_cast<float>(_rect.left + _percentage * barSize.x), static_cast<float>(_rect.top), 0.0f}, {1.0f, 0.0f}, {_backGroundColor}},
		{{static_cast<float>(_rect.left + _percentage * barSize.x), static_cast<float>(_rect.bottom), 0.0f}, {1.0f, 1.0f}, {_backGroundColor}},
		{{static_cast<float>(_rect.left + 1.0f * barSize.x), static_cast<float>(_rect.top), 0.0f}, {1.0f, 0.0f}, {_backGroundColor}},
		{{static_cast<float>(_rect.left + 1.0f * barSize.x), static_cast<float>(_rect.bottom), 0.0f}, {1.0f, 1.0f}, {_backGroundColor}}
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertexColor), vertices, true);
	return result;
}


HRESULT BarUI::CreateIndexView() {
	//インデックスデータの定義
	unsigned short indices[] = {
		0, 1, 2, 
		2, 1, 3,

		4, 5, 6,
		6, 7, 5
	};
	_indexBuffer = std::make_unique<IndexBuffer>(sizeof(indices), indices, DXGI_FORMAT_R16_UINT);
	return result;
}