#include "BattleFocus.h"

#include "Application.h"
#include "SceneManager.h"
#include "BattleScene.h"
#include "BattlePlayer.h"
#include "BattleEnemy.h"
#include "BattleCamera.h"
#include "BaseTex.h"
#include "ResourceTable.h"
#include "TransformString.h"
#include "Pipeline.h"


#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"

#include <algorithm>

BattleFocus::BattleFocus(BattlePlayer& player, BattleCamera& camera) : _player(player), _camera(camera) {
}

BattleFocus::~BattleFocus() {
}

void BattleFocus::Init() {
	CreateVertexView();
	CreateIndexView();
	CreateWorldView();

	_texture = std::make_unique<BaseTex>(TransformString::Utf8ToWide(PathMap::GetPath(("focus.png"))));
	_texture->Init();
	DescriptorHeapInit();
}

void BattleFocus::Update(int index) {
	auto enemies = g_sceneManager->GetBattleScene()->GetEnemies();
	if (enemies.empty()) return;
	index = std::clamp(index, 0, static_cast<int>(enemies.size()) - 1);
	_targetEnemy = enemies[index];
	_targetEnemyIndex = index;

	float dx = _camera.GetEyePos().x - _targetEnemy->GetPosition().x;
	float dy = _camera.GetEyePos().y - _targetEnemy->GetPosition().y;
	float dz = _camera.GetEyePos().z - _targetEnemy->GetPosition().z;
	float yaw = std::atan2(dx, dz);
	float pitch = std::atan2(dy, std::sqrt(dx * dx + dz * dz));

	XMVECTOR cameraPosVec = XMLoadFloat3(&_camera.GetEyePos());
	XMVECTOR enemyPosVec = XMLoadFloat3(&_targetEnemy->GetPosition());
	_targetDirection = XMVector3Normalize(XMVectorSubtract(cameraPosVec, enemyPosVec));
	float offset = 100.0f; // 目標位置のオフセット距離
	XMFLOAT3 moveXandZ;
	XMStoreFloat3(&moveXandZ, _targetDirection * offset);

	XMMATRIX rotatoin = XMMatrixRotationX(-pitch) * XMMatrixRotationY(yaw);
	XMMATRIX scale = XMMatrixScaling(3.0f, 3.0f, 3.0f);
	*_worldBuffer->GetPtr<XMMATRIX>() =
	   scale *
	rotatoin *
	XMMatrixTranslation(_targetEnemy->GetPosition().x + moveXandZ.x, _targetEnemy->GetPosition().y + 200.0f, _targetEnemy->GetPosition().z + moveXandZ.z);
}

void BattleFocus::Draw() {
	//描画準備 [パイプラインの設定]
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetFocusPSO().Get());
	//座標変換の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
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
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetModelPSO().Get());
}

void BattleFocus::CreateVertexView() {
	//頂点座標の設定 [キューブ]
	BaseVertex vertices[] = {
		//前面
		{{-20.0f, 20.0f, 1.0f}, {0.0f, 0.0f}},	// 左上
		{{-20.0f, -20.0f, 1.0f}, {0.0f, 1.0f}},	// 左下
		{{20.0f, 20.0f, 1.0f}, {1.0f, 0.0f}},		// 右上
		{{20.0f, -20.0f, 1.0f}, {1.0f, 1.0f}},	// 右下
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertex), vertices);
}

void BattleFocus::CreateIndexView() {
	//インデックスの設定 [キューブ]
	unsigned short indices[] = {
		0, 1, 2, 2, 1, 3, // 前面
	};

	_indexBuffer = std::make_unique<IndexBuffer>(sizeof(indices), indices, DXGI_FORMAT_R16_UINT);
}

void BattleFocus::CreateWorldView() {
	//ワールド変換の設定
	XMMATRIX worldMatrix = XMMatrixIdentity();
	_worldBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX), &worldMatrix);
}

void BattleFocus::DescriptorHeapInit() {
	//デスクリプタヒープの設定
	_descriptorHeap = std::make_unique<DescriptorHeap>(_descriptorHeapNum);
    _descriptorHeap->Init();
	auto handle = _descriptorHeap->Register(_texture.get());
}





