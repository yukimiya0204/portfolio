#include "EnemyBarUI.h"

#include "Application.h"
#include "Pipeline.h"

#include "VertexBuffer.h"
#include "IndexBuffer.h"

#include <algorithm>

EnemyBarUI::EnemyBarUI(EnemyBarUIInfo info, float* current, float* max, SceneData* sceneData)
	: _info(info), _current(current), _max(max), _sceneData(sceneData) {
}

EnemyBarUI::~EnemyBarUI() {
}

void EnemyBarUI::Init() {
	_sizeX = _info.rect.right - _info.rect.left;
	_sizeY = _info.rect.bottom - _info.rect.top;
	leftRight = { static_cast<float>(_info.rect.left), static_cast<float>(_info.rect.right) };
	topBottom = { static_cast<float>(_info.rect.top), static_cast<float>(_info.rect.bottom) };

	//頂点バッファの作成
	result = CreateVertexView();
	//インデックスバッファの作成
	result = CreateIndexView();
}

void EnemyBarUI::Update() {
	_percentage = std::clamp(*_current / *_max, 0.0f, 1.0f);
	Update_Rect();

	//頂点データの定義
	BaseVertexColor vertices[] = {
		{{leftRight.x, topBottom.x, 0.0f}, {0.0f, 0.0f}, {_info.color}},
		{{leftRight.x, topBottom.y, 0.0f}, {0.0f, 1.0f}, {_info.color}},
		{{leftRight.x + _percentage * _sizeX, topBottom.x, 0.0f}, {1.0f, 0.0f}, {_info.color}},
		{{leftRight.x + _percentage * _sizeX, topBottom.y, 0.0f}, {1.0f, 1.0f}, {_info.color}},

		{{leftRight.x + _percentage * _sizeX, topBottom.x, 0.0f}, {1.0f, 0.0f}, {_info.backGroundColor}},
		{{leftRight.x + _percentage * _sizeX, topBottom.y, 0.0f}, {1.0f, 1.0f}, {_info.backGroundColor}},
		{{leftRight.x + 1.0f * _sizeX, topBottom.x, 0.0f}, {1.0f, 0.0f}, {_info.backGroundColor}},
		{{leftRight.x + 1.0f * _sizeX, topBottom.y, 0.0f}, {1.0f, 1.0f}, {_info.backGroundColor}}
	};


	_vertexBuffer->UpdateBuffer(vertices, sizeof(vertices));
}

void EnemyBarUI::Draw() {
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());
	//インデックスバッファビューの設定
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());
	//描画コマンド
	g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffer->GetIndexCount(), 1, 0, 0, 0);
}


void EnemyBarUI::Terminate() {
}

HRESULT EnemyBarUI::CreateVertexView() {
	//頂点データの定義
	BaseVertexColor vertices[] = {
		{{leftRight.x, topBottom.x, 0.0f}, {0.0f, 0.0f}, {_info.color}},
		{{leftRight.x, topBottom.y, 0.0f}, {0.0f, 1.0f}, {_info.color}},
		{{leftRight.x + _percentage * _sizeX, topBottom.x, 0.0f}, {1.0f, 0.0f}, {_info.color}},
		{{leftRight.x + _percentage * _sizeX, topBottom.y, 0.0f}, {1.0f, 1.0f}, {_info.color}},

		{{leftRight.x + _percentage * _sizeX, topBottom.x, 0.0f}, {1.0f, 0.0f}, {_info.backGroundColor}},
		{{leftRight.x + _percentage * _sizeX, topBottom.y, 0.0f}, {1.0f, 1.0f}, {_info.backGroundColor}},
		{{leftRight.x + 1.0f * _sizeX, topBottom.x, 0.0f}, {1.0f, 0.0f}, {_info.backGroundColor}},
		{{leftRight.x + 1.0f * _sizeX, topBottom.y, 0.0f}, {1.0f, 1.0f}, {_info.backGroundColor}}
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertexColor), vertices, true);
	return result;
}


HRESULT EnemyBarUI::CreateIndexView() {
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

void EnemyBarUI::Update_Rect()
{
	const float windowWidth = static_cast<float>(g_app->GetWindowWidth());
	const float windowHeight = static_cast<float>(g_app->GetWindowHeight());

	const XMFLOAT2 hpBarSize = { windowWidth / 12.0f, windowHeight / 80.0f };
	_sizeX = hpBarSize.x;
	_sizeY = hpBarSize.y;

	const XMFLOAT3 enemyPos = *_info.position;
	const XMFLOAT3 head = XMFLOAT3{ enemyPos.x, enemyPos.y + _info.height, enemyPos.z };
	const XMVECTOR s = XMVector3Project(
		XMLoadFloat3(&head),
		0.0f, 0.0f,
		windowWidth, windowHeight,
		0.0f, 1.0f,
		_sceneData->proj, _sceneData->view,
		XMMatrixIdentity());

	const float sx = XMVectorGetX(s);
	const float sy = XMVectorGetY(s);

	leftRight = { sx - hpBarSize.x * 0.5f, sx + hpBarSize.x * 0.5f };
	topBottom = { sy - _info.offsetY - hpBarSize.y, sy - _info.offsetY };
}