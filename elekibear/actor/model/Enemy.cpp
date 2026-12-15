#include "Enemy.h"

#include "Application.h"
#include "Pipeline.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"
#include "BaseTex.h"
#include "Animator.h"
#include "common/ResourceTable.h"
#include "Player.h"
#include "CollisionManager.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>

namespace fs = std::filesystem;

HRESULT Enemy::result = S_OK;


Enemy::Enemy(FileMap::Enemy character, EnemyCpuData cpuData) : _characterId(character) {
}

Enemy::~Enemy() {
}


void Enemy::Init(FileMap::Enemy character, EnemyCpuData cpuData) {
	_position = XMFLOAT3(0.0f, 0.0f, 800.0f);
	_modelYawOffset = 0;

	_modelData = cpuData.modelData;
	_clipStand = cpuData.stand;
	_clipCombative = cpuData.combative;

	_animator = std::make_unique<Animator>();
	_animator->Init(&_modelData.skeleton);
	Init_BonePallete();

	result = CreateVertexView();
	if (FAILED(result)) {
		assert(0);
	}

	result = CreateIndexView();
	if (FAILED(result)) {
		assert(0);
	}
	CreateWorldView();
	DescriptorHeapInit();
	CreateBoundingBox();
	g_collisionManager->SetBoundingBox(&_boundingBox);
}


void Enemy::Update(float cameraYaw) {
	const float deltaTime = Update_DeltatimeCalc();
	if (isTargeting) {
		Update_CombativeAnim(deltaTime);
	}
	else {
		Update_StandAnim(deltaTime);
	}

	Update_Gravity(deltaTime);

	_boundingBox.Center = _position;
	*_worldBuffer->GetPtr<XMMATRIX>() = XMMatrixRotationY(_yaw + _modelYawOffset) * XMMatrixTranslation(_position.x, _position.y, _position.z);
}

void Enemy::Draw() {
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetModelPSO().Get());
	//座標変換の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
	//ボーン行列の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(3, _bonePaletteBuffer->GetGPUAddress());
	Draw_Model();
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}

void Enemy::Init_LoadModel(AssimpLoader& loader, FileMap::Enemy& character) {
	float _modelYawOffset = XM_PI; // モデルの初期向きのオフセット

	std::string modelFile = FileMap::GetFileName(character);
	std::string modelPath = PathMap::GetPath(modelFile);

	loader.LoadModelData(modelPath, _modelData);
}


void Enemy::Init_BonePallete() {
	std::array<XMMATRIX, MAX_BONES> bonePalette{};
	for (auto& m : bonePalette) {
		m = XMMatrixIdentity();
	}
	_bonePaletteBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX) * bonePalette.size(), bonePalette.data());
}


float Enemy::Update_DeltatimeCalc() {
	const auto now = std::chrono::steady_clock::now();
	const float deltaTime = std::clamp(std::chrono::duration<float>(now - _previousUpdate).count(), 0.0f, 1.0f);
	_previousUpdate = now;
	return deltaTime;
}


void Enemy::Update_CombativeAnim(float deltaTime) {
	auto bonePalette = _animator->Update(deltaTime, _clipCombative, true);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());
}

void Enemy::Update_StandAnim(float deltaTime) {
	auto bonePalette = _animator->Update(deltaTime, _clipStand, true);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());
}

void Enemy::Update_Gravity(float deltaTime) {
	constexpr float floorHalfSize = 2000.0f;
	const bool aboveFloor = std::abs(_position.x) <= floorHalfSize && std::abs(_position.z) <= floorHalfSize;
	_verticalSpeed -= 9.8f * deltaTime;
	const float nextY = _position.y + _verticalSpeed * deltaTime;
	if (aboveFloor && _position.y >= 0.0f && nextY <= 0.0f) {
		_position.y = 0.0f;
		_verticalSpeed = 0.0f;
	}
	else {
		_position.y = nextY;
	}
}

void Enemy::Draw_Model() {
	for (size_t i = 0; i < _modelData.meshes.size(); ++i) {
		//頂点バッファビューの設定
		g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffers[i]->GetVertexBufferView());
		//インデックスバッファビューの設定
		g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffers[i]->GetIndexBufferView());

		auto materialHeap = _descriptorHeap->GetDescriptorHeap();
		g_app->GetCmdList()->SetDescriptorHeaps(1, &materialHeap);
		g_app->GetCmdList()->SetGraphicsRootDescriptorTable(4, _descriptorHeap->GetDescriptorHandles()[i]->_gpuHandle);

		//描画コマンド
		g_app->GetCmdList()->DrawIndexedInstanced(_indexBuffers[i]->GetIndexCount(), 1, 0, 0, 0);
	}
}

