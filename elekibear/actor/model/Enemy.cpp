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

#include <algorithm>
#include <array>
#include <cctype>
#include <filesystem>

namespace fs = std::filesystem;

HRESULT Enemy::result = S_OK;


Enemy::Enemy(FileMap::Character character) {
	Init(character);
}

Enemy::~Enemy() {
}

void Enemy::Init(FileMap::Character character) {
	AssimpLoader loader;

	_position = XMFLOAT3(0.0f, 0.0f, 0.0f);
	float _modelYawOffset = XM_PI; // モデルの初期向きのオフセット

	std::string modelFile = FileMap::GetFileName(character);
	std::string modelPath = PathMap::GetPath(modelFile);

	loader.LoadModelData(modelPath, _modelData);

	const std::string animationPath = PathMap::GetPath("Stand.fbx");
	loader.LoadClipData(animationPath, _clipStand, _modelData.skeleton);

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


void Enemy::Update(float cameraYaw) {
	isCombative = false;

	const auto now = std::chrono::steady_clock::now();
	const float deltaTime = std::clamp(std::chrono::duration<float>(now - _previousUpdate).count(), 0.0f, 1.0f);
	_previousUpdate = now;


	auto bonePalette = _animator->Update(deltaTime, _clipStand);
	std::memcpy(
		_bonePaletteBuffer->GetPtr<XMMATRIX>(),
		bonePalette.data(),
		sizeof(XMMATRIX) * bonePalette.size());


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

void Enemy::Draw() {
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


//関数
void Init_LoadModel(AssimpLoader& loader, FileMap::Character& character); //33 ~ 39行目の処理を格納する
void Init_LoadModelAnim(AssimpLoader& loader); //41 ~ 42行目の処理を格納する
void Init_BonePallete();//44 ~ 52行目の処理を格納する

void Update_InitFlag();//69行目の処理を格納する
float Update_DeltatimeCalc();//71 ~ 73行目の処理を格納する
void Update_CombativeAnim(float deltaTime);//76 ~ 80行目の処理を格納する
void Update_StandAnim(float deltaTime);//後で追加する 行の処理を格納する
void Update_Gravity(float deltaTime);//83 ~ 93行目の処理を格納する

void Draw_Model();
