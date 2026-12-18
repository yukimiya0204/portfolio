#include "Focus.h"

#include "Application.h"
#include "Player.h"
#include "Camera.h"
#include "Enemy.h"
#include "BaseTex.h"
#include "ResourceTable.h"
#include "TransformString.h"
#include "Pipeline.h"


#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"

Focus::Focus(Player& player, Camera& camera) : _player(player), _camera(camera) {
}

Focus::~Focus() {

}

void Focus::Init() {
	CreateVertexView();
	CreateIndexView();
	CreateWorldView();

	_texture = std::make_unique<BaseTex>(TransformString::Utf8ToWide(PathMap::GetPath(("focus.png"))));
   _texture->Init();
	DescriptorHeapInit();
}

void Focus::Update() {
	Targeting = false;

	Update_IsTargetingEnemy();

	if (Targeting == false) {
		_player.SetTargetEnemy(nullptr);
		_player.SetTargeting(false);
	}
	else {
		Update_SetFocusImage();
	}
}

void Focus::Draw() {
	if(Targeting == false) return;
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

void Focus::CreateVertexView() {
	BaseVertex vertices[] = {
		{{-20.0f, 20.0f, 1.0f}, {0.0f, 0.0f}},	// 左上
		{{-20.0f, -20.0f, 1.0f}, {0.0f, 1.0f}},	// 左下
		{{20.0f, 20.0f, 1.0f}, {1.0f, 0.0f}},	// 右上
		{{20.0f, -20.0f, 1.0f}, {1.0f, 1.0f}},	// 右下
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(vertices), sizeof(BaseVertex), vertices);
}

void Focus::CreateIndexView() {
	unsigned short indices[] = {
		0, 1, 2, 2, 1, 3, 
	};

	_indexBuffer = std::make_unique<IndexBuffer>(sizeof(indices), indices, DXGI_FORMAT_R16_UINT);
}

void Focus::CreateWorldView() {
	//ワールド変換の設定
	XMMATRIX worldMatrix = XMMatrixIdentity();
	_worldBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX), &worldMatrix);
}

void Focus::DescriptorHeapInit() {
	//デスクリプタヒープの設定
	_descriptorHeap = std::make_unique<DescriptorHeap>(_descriptorHeapNum);
    _descriptorHeap->Init();
	auto handle = _descriptorHeap->Register(_texture.get());
}


void Focus::Update_IsTargetingEnemy() {
	std::vector<Enemy*>& enemies = g_app->GetEnemies();

	for (auto& enemy : enemies) {
		XMFLOAT3 playerPos = _player.GetPosition();
		XMFLOAT3 enemyPos = enemy->GetPosition();
		if (maxDistance > XMVectorGetX(XMVector3Length(XMVectorSubtract(XMLoadFloat3(&playerPos), XMLoadFloat3(&enemyPos))))) {
			_targetEnemy = enemy;
			Targeting = true;
		}
		else
		{
			enemy->SetTargeting(false);
		}
	}
}

void Focus::Update_SetFocusImage()
{
	_player.SetTargeting(true);
	_player.SetTargetEnemy(_targetEnemy);
	_targetEnemy->SetTargeting(true);


	float dx = _camera.GetEyePos().x - _targetEnemy->GetPosition().x;
	float dy = _camera.GetEyePos().y - _targetEnemy->GetPosition().y;
	float dz = _camera.GetEyePos().z - _targetEnemy->GetPosition().z;
	float yaw = std::atan2(dx, dz);
	float pitch = std::atan2(dy, std::sqrt(dx * dx + dz * dz));

	XMVECTOR cameraPosVec = XMLoadFloat3(&_camera.GetEyePos());
	XMVECTOR enemyPosVec = XMLoadFloat3(&_targetEnemy->GetPosition());
	_targetDirection = XMVector3Normalize(XMVectorSubtract(cameraPosVec, enemyPosVec));
	float offset = 50.0f; // 目標位置のオフセット距離
	XMFLOAT3 moveXandZ;
	XMStoreFloat3(&moveXandZ, _targetDirection * offset);

	XMMATRIX rotatoin = XMMatrixRotationY(yaw) * XMMatrixRotationX(pitch);
	*_worldBuffer->GetPtr<XMMATRIX>() =
		rotatoin *
		XMMatrixTranslation(_targetEnemy->GetPosition().x + moveXandZ.x, _targetEnemy->GetPosition().y + 120.0f, _targetEnemy->GetPosition().z + moveXandZ.z);
}

