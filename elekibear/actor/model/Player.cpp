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

#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>

namespace fs = std::filesystem;



HRESULT Player::result = S_OK;



Player::Player(FileMap::Character character) {
	Init(character);
}

Player::~Player() {
}

void Player::Init(FileMap::Character character) {
	AssimpLoader loader;

	_position = XMFLOAT3(0.0f, 0.0f, 0.0f);
	float _modelYawOffset = XM_PI; // モデルの初期向きのオフセット

	std::string modelFile = FileMap::GetFileName(character);
	const std::string modelPath = PathMap::GetPath(modelFile);

	loader.LoadModelData(modelPath, _modelData);
	const std::string animationPath = PathMap::GetPath("Walk.fbx");
	loader.LoadClipData(animationPath, _clipWalk, _modelData.skeleton);

	const std::string animationPath1 = PathMap::GetPath("Run.fbx");
	loader.LoadClipData(animationPath1, _clipRun, _modelData.skeleton);

	const std::string animationPath2 = PathMap::GetPath("Stand.fbx");
	loader.LoadClipData(animationPath2, _clipStand, _modelData.skeleton);
	
	const std::string animationPath3 = PathMap::GetPath("Punch.fbx");
	loader.LoadClipData(animationPath3, _clipPunch, _modelData.skeleton);

	_animator = std::make_unique<Animator>();

	_animator->Init(&_modelData.skeleton);

	std::array<XMMATRIX, MAX_BONES> bonePalette{};
	for (auto& m : bonePalette) {
		m = XMMatrixIdentity();
	}
	_bonePaletteBuffer = std::make_unique<ConstantBuffer>(sizeof(XMMATRIX) * bonePalette.size(), bonePalette.data());
	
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
}


void Player::Update(float cameraYaw) {
	float speed = 100.0f; //後でパラメータ化

	bool isRunning = false;
	bool isPunching = false;

	const auto now = std::chrono::steady_clock::now();
	const float deltaTime = std::clamp(std::chrono::duration<float>(now - _previousUpdate).count(), 0.0f, 1.0f);
	_previousUpdate = now;

	const XMVECTOR forward = XMVectorSet(std::sin(cameraYaw), 0.0f, std::cos(cameraYaw), 0.0f);
	const XMVECTOR right = XMVectorSet(std::cos(cameraYaw), 0.0f, -std::sin(cameraYaw), 0.0f);

	XMVECTOR move = XMVectorZero();

	if (GetAsyncKeyState('W') & 0x8000) { move = XMVectorAdd(move, forward); }
	if (GetAsyncKeyState('S') & 0x8000) { move = XMVectorSubtract(move, forward); }
	if (GetAsyncKeyState('D') & 0x8000) { move = XMVectorAdd(move, right); }
	if (GetAsyncKeyState('A') & 0x8000) { move = XMVectorSubtract(move, right); }
	if (GetAsyncKeyState(VK_SHIFT) & 0x8000) { isRunning = true; }
	if (GetAsyncKeyState(VK_SPACE) & 0x8000) { isPunching = true; }

	bool isMoving = XMVectorGetX(XMVector3LengthSq(move)) > 0.0f;

	if (isRunning) speed *= 4.0f;
	//移動
	if (isMoving && !isPunching) {
		const XMVECTOR dir = XMVector3Normalize(move);

		const XMVECTOR step = XMVectorScale(dir, speed * deltaTime);
		XMStoreFloat3(&_position, XMVectorAdd(XMLoadFloat3(&_position), step));

		const float targetYaw = std::atan2(XMVectorGetX(move), XMVectorGetZ(move));
		const float yawDiff = WrapAngle(targetYaw - _yaw);
		const float maxYawChange = 12.0f * deltaTime;
		_yaw = WrapAngle(_yaw + std::clamp(yawDiff, -maxYawChange, maxYawChange));
	}

	if(isPunching)
	{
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
		

		auto bonePalette = _animator->Update(deltaTime, _clipPunch);
		std::memcpy(
			_bonePaletteBuffer->GetPtr<XMMATRIX>(),
			bonePalette.data(),
			sizeof(XMMATRIX) * bonePalette.size());
	}
	else if(isMoving && isRunning)
	{
		auto bonePalette = _animator->Update(deltaTime, _clipRun);
		std::memcpy(
			_bonePaletteBuffer->GetPtr<XMMATRIX>(),
			bonePalette.data(),
			sizeof(XMMATRIX) * bonePalette.size());
	}
	else if (isMoving)
	{
		auto bonePalette = _animator->Update(deltaTime, _clipWalk);
		std::memcpy(
			_bonePaletteBuffer->GetPtr<XMMATRIX>(),
			bonePalette.data(),
			sizeof(XMMATRIX) * bonePalette.size());
	}
	else
	{
		auto bonePalette = _animator->Update(deltaTime, _clipStand);
		std::memcpy(
			_bonePaletteBuffer->GetPtr<XMMATRIX>(),
			bonePalette.data(),
			sizeof(XMMATRIX) * bonePalette.size());
	}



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

	*_worldBuffer->GetPtr<XMMATRIX>() = XMMatrixRotationY(_yaw + _modelYawOffset) * XMMatrixTranslation(_position.x, _position.y, _position.z);
}

void Player::Draw() {
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetModelPSO().Get());
	//座標変換の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(1, _worldBuffer->GetGPUAddress());
	//ボーン行列の設定
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(3, _bonePaletteBuffer->GetGPUAddress());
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
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}

//Init関数内
void Init_LoadModel(AssimpLoader& loader, FileMap::Character& character); //38 ~ 44行の処理を格納する 
void Init_LoadModelAnim(AssimpLoader& loader); // 45 ~ 55行の処理を格納する
void Init_BonePallete();// 57 ~ 65行の処理を格納する

//Update関数内

void Update_InitFlag(); //84 ~ 85行目の処理を格納する
float Update_DeltatimeCalc(); // 87 ~ 89行目の処理を格納する
void Update_CameraVec(float cameraYaw); //91 ~ 92行目の処理を格納する
void Update_Position(XMVECTOR move); // 103 ~ 117行目の処理を格納する
void Update_PunchAnim(float deltaTime); //119 ~ 145行目の処理を格納する
void Update_RunAnim(float deltaTime); // 146 ~153行目の処理を格納する
void Update_WalkAnim(float deltaTime); // 154 ~ 161行目の処理を格納する 
void Update_StandAnim(float deltaTime); // 162 ~ 169行目の処理を格納する
void Update_Gravity(float deltaTime); // 173 ~ 183行目の処理を格納する

//Draw関数内
void Draw_Model(); // 194 ~ 206行目の処理を格納する




