#include "BattlePlayer.h"

#include "Application.h"
#include "Pipeline.h"
#include "SceneManager.h"
#include "BattleEnemy.h"
#include "BattleScene.h"
#include "BattleCamera.h"
#include "VertexBuffer.h"
#include "IndexBuffer.h"
#include "ConstantBuffer.h"
#include "DescriptorHeap.h"
#include "BaseTex.h"
#include "Animator.h"
#include "Focus.h"
#include "Enemy.h"
#include "ResourceTable.h"
#include "TransformString.h"
#include "Skill.h"
#include "Magic.h"
#include "TurnManager.h"
#include "CollisionManager.h"

#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>

namespace fs = std::filesystem;
using namespace DirectX;



HRESULT BattlePlayer::result = S_OK;



BattlePlayer::BattlePlayer() {
}

BattlePlayer::~BattlePlayer() {
}

void BattlePlayer::Init(FileMap::Player character, PlayerBattleCpuData cpuData, int index) {
	_playerIndex = index;
	_position = XMFLOAT3(200.0f * (_playerIndex - 2), 0.0f, -300.0f);
	_id = cpuData.id;
	_homePosition = _position;

	_modelData = cpuData.modelData;
	_status = cpuData.status;
	_clipStand = cpuData.stand;
	_clipDead = cpuData.dead;
	_clipEmote = cpuData.emote;

	_skill = new Skill();
	_skill->Init(cpuData.skill, &_status);
	_magic = new Magic();
	_magic->Init(cpuData.magic, &_status);

	_animator = std::make_unique<Animator>();
	_animator->Init(&_modelData.skeleton);
	Init_BonePallete();
	_targetEnemyIndex = (g_sceneManager->GetBattleScene()->GetEnemies().size() - 1) / 2;
	_targetEnemy = g_sceneManager->GetBattleScene()->GetEnemies()[_targetEnemyIndex];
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

	_timer = new Timer(0.5f);
}


void BattlePlayer::Update() {
	Update_RefreshTarget();
	const float deltaTime = Update_DeltatimeCalc();
	
	if(!isAlive)
	{
		if(!isDeadStarted)
		{
			isDeadStarted = true;
			_animator->Reset();
		}
		Update_DeadAnim(deltaTime);
		return;
	}

	if (!g_sceneManager->GetBattleScene()->GetCamera()->GetIsDefault() && canEmote)
	{
		canEmote = false;
		isEmoting = true;
	}

	if (isEmoting) {
		Update_Emote(deltaTime);
	}
	else if (!g_sceneManager->GetBattleScene()->GetCamera()->GetIsDefault())
	{
		Update_StandAnim(deltaTime);
	}


	if (isAttackFinished)
	{
		_position = _homePosition;
		isAttackFinished = false;
		canAct = false;
		g_sceneManager->GetBattleScene()->SetTurnFinished();
		g_sceneManager->GetBattleScene()->SetIsTurning(true);
	}

	//AとDでターゲットを切り替える
	bool isADown = (GetAsyncKeyState('A') & 0x8000) != 0;
	bool isDDown = (GetAsyncKeyState('D') & 0x8000) != 0;
	bool isEDown = (GetAsyncKeyState('E') & 0x8000) != 0;
	bool isQDown = (GetAsyncKeyState('Q') & 0x8000) != 0;
	if (!isEmoting && canAct && g_sceneManager->GetBattleScene()->GetCamera()->GetIsDefault()) {
		// 予約
		if (isEDown && !wasEDown && !isEAttacking)
		{
			canDamage = true;
			isEAttacking = true;
			isAttackFinished = false;
			_animator->Reset();
		}
		else if (isQDown && !wasQDown && !isQAttacking)
		{
			canDamage = true;
			isQAttacking = true;
			isAttackFinished = false;
			_animator->Reset();
		}

		wasEDown = isEDown;
		wasQDown = isQDown;

		if (!isEAttacking && !isQAttacking) {
			if (isADown && !wasADown)
			{
				_targetEnemyIndex--; if (_targetEnemyIndex < 0) _targetEnemyIndex = g_sceneManager->GetBattleScene()->GetEnemies().size() - 1;
			}
			if (isDDown && !wasDDown) {
				_targetEnemyIndex++; if (_targetEnemyIndex >= g_sceneManager->GetBattleScene()->GetEnemies().size()) _targetEnemyIndex = 0;
			}
		}
		_targetEnemy = g_sceneManager->GetBattleScene()->GetEnemies()[_targetEnemyIndex];

		if (isEAttacking)
		{
			if (canDamage) { _skill->Update(_targetEnemy->GetStatus()); canDamage = false; }
			Update_Skill(deltaTime);
		}
		else if (isQAttacking)
		{
			Update_Magic(deltaTime);

		}

		wasADown = isADown;
		wasDDown = isDDown;

	}

	if (!isEmoting && !isEAttacking && !isQAttacking && _targetEnemy &&
		g_sceneManager->GetBattleScene()->GetCamera()->GetIsDefault())
	{
		Update_StandAnim(deltaTime);
		Update_RotToTarget();
	}

	Update_Gravity(deltaTime);

	*_worldBuffer->GetPtr<XMMATRIX>() = 
		XMMatrixRotationY(_yaw + _modelYawOffset) * 
		XMMatrixTranslation(_position.x, _position.y, _position.z);
}

void BattlePlayer::Draw() {
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetModelPSO().Get());
	//座標変換の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
	//ボーン行列の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(3, _bonePaletteBuffer->GetGPUAddress());
	Draw_Model();
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}

void BattlePlayer::Init_LoadModel(AssimpLoader& loader, FileMap::Player& character) {
	float _modelYawOffset = XM_PI; // モデルの初期向きのオフセット

	std::string modelFile = FileMap::GetFileName(character);
	const std::string modelPath = PathMap::GetPath(modelFile);

	loader.LoadModelData(modelPath, _modelData);
}

void BattlePlayer::Init_BonePallete() {
	std::array<XMMATRIX, MAX_BONES> bonePalette{};
	for (auto& m : bonePalette) {
		m = XMMatrixIdentity();
	}
	_bonePaletteBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX) * bonePalette.size(), bonePalette.data());
}

void BattlePlayer::Init_Status() {
	_status.Init();
}

float BattlePlayer::Update_DeltatimeCalc() {
	const auto now = std::chrono::steady_clock::now();
	const float deltaTime = std::clamp(std::chrono::duration<float>(now - _previousUpdate).count(), 0.0f, 1.0f);
	_previousUpdate = now;
	return deltaTime;
}

void BattlePlayer::Update_CameraVec(float cameraYaw) {
	_forward = XMVectorSet(std::sin(cameraYaw), 0.0f, std::cos(cameraYaw), 0.0f);
	_right = XMVectorSet(std::cos(cameraYaw), 0.0f, -std::sin(cameraYaw), 0.0f);
}

void BattlePlayer::Update_RotToTarget() {
	XMVECTOR targetPos = XMLoadFloat3(&_targetEnemy->GetPosition());
	XMVECTOR playerPos = XMLoadFloat3(&_position);
	XMVECTOR targetDir = XMVectorSubtract(targetPos, playerPos);

	targetDir = XMVectorSetY(targetDir, 0.0f);
	targetDir = XMVector3Normalize(targetDir);
	const float targetYaw = std::atan2(XMVectorGetX(targetDir), XMVectorGetZ(targetDir));
	const float yawDiff = WrapAngle(targetYaw - _yaw);
	_yaw = WrapAngle(_yaw + yawDiff);

}



void BattlePlayer::Update_StandAnim(float deltaTime) {
	auto bonePalette = _animator->Update(deltaTime, _clipStand, true);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());
}

void BattlePlayer::Update_DeadAnim(float deltaTime) {
	auto bonePalette = _animator->Update(deltaTime, _clipDead, true);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());
}



void BattlePlayer::Update_Gravity(float deltaTime) {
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

void BattlePlayer::Update_Skill(float deltaTime) {
	XMVECTOR playerPosVec = XMLoadFloat3(&_position);
	XMVECTOR enemyPosVec = XMLoadFloat3(&_targetEnemy->GetPosition());

	XMVECTOR targetDir = XMVector3Normalize(XMVectorSubtract(enemyPosVec, playerPosVec));
	float offset = 100.0f; // 目標位置のオフセット距離
	XMVECTOR newPos = XMVectorSubtract(enemyPosVec, XMVectorScale(targetDir, offset));
	XMFLOAT3 out;
	XMStoreFloat3(&out, newPos);
	_position.x = out.x;
	_position.z = out.z;


	const float targetYaw = std::atan2(XMVectorGetX(targetDir), XMVectorGetZ(targetDir));
	const float yawDiff = WrapAngle(targetYaw - _yaw);
	_yaw = WrapAngle(_yaw + yawDiff);


	auto bonePalette = _animator->Update(deltaTime, _skill->GetClip(), false);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());

	if (_animator->IsFinished(_skill->GetClip()))
	{
		isEAttacking = false;
		isAttackFinished = true;
		_animator->Reset();
		if (_targetEnemy->GetStatus().hp <= 0.0f)
		{
			_targetEnemy->SetIsAlive(false);
			if (_targetEnemy->GetIsAlive()) assert(0);

			g_sceneManager->GetBattleScene()->GetTurnManager()->RemoveTurn((void*)_targetEnemy);
			_targetEnemy->SetNullTargetPlayer();
			g_sceneManager->GetBattleScene()->RemoveEnemy(_targetEnemyIndex);
			
			_targetEnemyIndex = 0;
			_targetEnemy = nullptr;

			if (!g_sceneManager->GetBattleScene()->GetEnemies().empty()) {
				_targetEnemy = g_sceneManager->GetBattleScene()->GetEnemies()[_targetEnemyIndex];
			}
			else
			{
				g_sceneManager->GetBattleScene()->SetIsSceneFinished(true);
				g_sceneManager->GetBattleScene()->DidWin(true);
			}
		}
	}
}

void BattlePlayer::Update_Magic(float deltaTime) {
	Update_RotToTarget();
	auto bonePalette = _animator->Update(deltaTime, _magic->GetClip(), false);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());

	if (_animator->IsFinished(_magic->GetClip()))
	{
		if (canDamage) {
			canDamage = false;
			_magic->Update(_targetEnemy->GetStatus());
		}

		_timer->Update(deltaTime);
		Update_StandAnim(deltaTime);
		Update_RotToTarget();

		if (_timer->IsFinished())
		{
			isQAttacking = false;
			isAttackFinished = true;
			_timer->Reset();
			_animator->Reset();

		
			if (_targetEnemy->GetStatus().hp <= 0.0f)
			{
				_targetEnemy->SetIsAlive(false);
				if (_targetEnemy->GetIsAlive()) assert(0);

				g_sceneManager->GetBattleScene()->GetTurnManager()->RemoveTurn((void*)_targetEnemy);
				_targetEnemy->SetNullTargetPlayer();
				g_sceneManager->GetBattleScene()->RemoveEnemy(_targetEnemyIndex);

				_targetEnemyIndex = 0;
				_targetEnemy = nullptr;

				if (!g_sceneManager->GetBattleScene()->GetEnemies().empty()) {
					_targetEnemy = g_sceneManager->GetBattleScene()->GetEnemies()[_targetEnemyIndex];
				}
				else
				{
					g_sceneManager->GetBattleScene()->SetIsSceneFinished(true);
					g_sceneManager->GetBattleScene()->DidWin(true);
				}
			}
		}
	}
}

void BattlePlayer::Update_Emote(float deltaTime) {

	auto bonePalette = _animator->Update(deltaTime, _clipEmote, false);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());

	if (_animator->IsFinished(_clipEmote))
	{
		_emoteCount--;
		if (_emoteCount <= 0)	isEmoting = false;
		_animator->Reset();
	}
}

void BattlePlayer::Update_RefreshTarget() {
	auto enemies = g_sceneManager->GetBattleScene()->GetEnemies();
	if (enemies.empty()) { _targetEnemy = nullptr; return; }
	_targetEnemyIndex = std::clamp(_targetEnemyIndex, 0, static_cast<int>(enemies.size()) - 1);
	_targetEnemy = enemies[_targetEnemyIndex];
}

void BattlePlayer::Draw_Model() {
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



