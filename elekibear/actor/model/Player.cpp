#include "Player.h"

#include "Application.h"
#include "Pipeline.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"
#include "BaseTex.h"
#include "Animator.h"
#include "Focus.h"
#include "Enemy.h"
#include "common/ResourceTable.h"
#include "CollisionManager.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>

namespace fs = std::filesystem;

HRESULT Player::result = S_OK;



Player::Player(FileMap::Player character, PlayerCpuData cpuData) : _characterId(character) {
}

Player::~Player() {
}


void Player::Init(FileMap::Player character, PlayerCpuData cpuData) {
	_position = XMFLOAT3(0.0f, 0.0f, 0.0f);
	_previousPos = _position;

	_modelData = cpuData.modelData;
	_clipWalk = cpuData.walk;
	_clipRun = cpuData.run;
	_clipStand = cpuData.stand;
	_clipPunch = cpuData.punch;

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


void Player::Update(float cameraYaw) {
	_previousPos = _position;

	Update_InitFlag();
	const float deltaTime = Update_DeltatimeCalc();
	Update_CameraVec(cameraYaw);

	XMVECTOR move = XMVectorZero();

	if (GetAsyncKeyState('W') & 0x8000) { move = XMVectorAdd(move, _forward); }
	if (GetAsyncKeyState('S') & 0x8000) { move = XMVectorSubtract(move, _forward); }
	if (GetAsyncKeyState('D') & 0x8000) { move = XMVectorAdd(move, _right); }
	if (GetAsyncKeyState('A') & 0x8000) { move = XMVectorSubtract(move, _right); }
	if (GetAsyncKeyState(VK_SHIFT) & 0x8000) { isRunning = true; }
	const bool isSpaceDown = GetAsyncKeyState(VK_SPACE) & 0x8000;

	Update_PunchReservation(isSpaceDown);
	
	isMoving = XMVectorGetX(XMVector3LengthSq(move)) > 0.0f && !isPunching;

	Update_DecideAnimation(deltaTime, move);

	Update_Gravity(deltaTime);

	Update_CheckXZCollision();

	*_worldBuffer->GetPtr<XMMATRIX>() = 
		XMMatrixRotationY(_yaw + _modelYawOffset) * 
		XMMatrixTranslation(_position.x, _position.y, _position.z);

	char buf[128];
	sprintf_s(buf, "dt=%.4f pos=(%.2f, %.2f, %.2f)\n", deltaTime, _position.x, _position.y, _position.z);
	OutputDebugStringA(buf);
	
}

void Player::Draw() {
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetModelPSO().Get());
	//座標変換の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
	//ボーン行列の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(3, _bonePaletteBuffer->GetGPUAddress());
	Draw_Model();
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}

void Player::Init_LoadModel(AssimpLoader& loader, FileMap::Player& character) {
	float _modelYawOffset = XM_PI; // モデルの初期向きのオフセット

	std::string modelFile = FileMap::GetFileName(character);
	const std::string modelPath = PathMap::GetPath(modelFile);

	loader.LoadModelData(modelPath, _modelData);
}


void Player::Init_BonePallete() {
	std::array<XMMATRIX, MAX_BONES> bonePalette{};
	for (auto& m : bonePalette) {
		m = XMMatrixIdentity();
	}
	_bonePaletteBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX) * bonePalette.size(), bonePalette.data());
}

void Player::Update_InitFlag() {
	isMoving = false;
	isRunning = false;
}

float Player::Update_DeltatimeCalc() {
	const auto now = std::chrono::steady_clock::now();
	const float deltaTime = std::clamp(std::chrono::duration<float>(now - _previousUpdate).count(), 0.0f, 0.05f);
	_previousUpdate = now;
	return deltaTime;
}

void Player::Update_CameraVec(float cameraYaw) {
	_forward = XMVectorSet(std::sin(cameraYaw), 0.0f, std::cos(cameraYaw), 0.0f);
	_right = XMVectorSet(std::cos(cameraYaw), 0.0f, -std::sin(cameraYaw), 0.0f);
}

void Player::Update_Position(XMVECTOR move, float speed, float deltaTime) {
	if (isMoving && !isPunching) {
		const XMVECTOR dir = XMVector3Normalize(move);

		const XMVECTOR step = XMVectorScale(dir, speed * deltaTime);
		XMStoreFloat3(&_position, XMVectorAdd(XMLoadFloat3(&_position), step));

		const float targetYaw = std::atan2(XMVectorGetX(move), XMVectorGetZ(move));
		const float yawDiff = WrapAngle(targetYaw - _yaw);
		const float maxYawChange = 12.0f * deltaTime;
		_yaw = WrapAngle(_yaw + std::clamp(yawDiff, -maxYawChange, maxYawChange));
	}
}

void Player::Update_DecideAnimation(float deltaTime, XMVECTOR move)
{
	float nowSpeed = isMoving ? (isRunning ? speed * 4.0f : speed) : 0.0f;
	Update_Position(move, nowSpeed, deltaTime);

	if (isPunching)
	{
		Update_PunchAnim(deltaTime);
	}
	else if (isMoving && isRunning)
	{
		Update_RunAnim(deltaTime);
	}
	else if (isMoving)
	{
		Update_WalkAnim(deltaTime);
	}
	else
	{
		Update_StandAnim(deltaTime);
	}
}

void Player::Update_PunchAnim(float deltaTime) {
	if (isTargeting)
	{
		XMVECTOR playerPosVec = XMLoadFloat3(&_position);
		XMVECTOR enemyPosVec = XMLoadFloat3(&_targetEnemy->GetPosition());

		XMVECTOR targetDir = XMVector3Normalize(XMVectorSubtract(enemyPosVec, playerPosVec));
		float offset = 75.0f; // 目標位置のオフセット距離
		XMVECTOR newPos = XMVectorSubtract(enemyPosVec, XMVectorScale(targetDir, offset));
		XMFLOAT3 out;
		XMStoreFloat3(&out, newPos);
		_position.x = out.x;
		_position.z = out.z;

		const float targetYaw = std::atan2(XMVectorGetX(targetDir), XMVectorGetZ(targetDir));
		const float yawDiff = WrapAngle(targetYaw - _yaw);
		_yaw = WrapAngle(_yaw + yawDiff);
	}
	

	auto bonePalette = _animator->Update(deltaTime, _clipPunch, false);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());

	if (_animator->IsFinished(_clipPunch))
	{
		isPunching = false;
		isAttackFinished = true;
		_animator->Reset();
	}
}

void Player::Update_PunchReservation(bool isSpaceDown){
	if (isSpaceDown && !wasSpaceDown && !isPunching)
	{
		isPunching = true;
		isAttackFinished = false;
		_animator->Reset();
	}

	wasSpaceDown = isSpaceDown;

}

void Player::Update_RunAnim(float deltaTime) {
	auto bonePalette = _animator->Update(deltaTime, _clipRun, true);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());
}

void Player::Update_WalkAnim(float deltaTime) {
	auto bonePalette = _animator->Update(deltaTime, _clipWalk, true);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());
}

void Player::Update_StandAnim(float deltaTime) {
	auto bonePalette = _animator->Update(deltaTime, _clipStand, true);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());
}

void Player::Update_Gravity(float deltaTime) {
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

void Player::Update_CheckXZCollision()
{
	XMFLOAT3 _nextPos = _position;
	float centerY = _nextPos.y + _boundingBox.Center.y;

	_boundingBox.Center = XMFLOAT3(_nextPos.x, centerY, _previousPos.z);
	if (g_collisionManager->CheckCollision(&_boundingBox)) _position.x = _previousPos.x;

	_boundingBox.Center = XMFLOAT3(_position.x, centerY, _nextPos.z);
	if (g_collisionManager->CheckCollision(&_boundingBox)) _position.z = _previousPos.z;
	_boundingBox.Center = XMFLOAT3(_position.x, centerY, _position.z);
}

void Player::Draw_Model() {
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

void Update_CheckCollision(); //115 ~ 123




