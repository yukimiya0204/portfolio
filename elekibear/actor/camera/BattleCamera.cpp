#include "BattleCamera.h"

#include "Application.h"
#include "SceneManager.h"
#include "BattleScene.h"
#include "Pipeline.h"
#include "BattlePlayer.h"
#include "BattleEnemy.h"

#include <algorithm>

using namespace DirectX;

BattleCamera::BattleCamera() {
}

BattleCamera::~BattleCamera(){
	if(_sceneBuffer) {
		_sceneBuffer->Unmap(0, nullptr);
	}
}

void BattleCamera::Init(BattlePlayer& player) {
	const auto heap = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
	constexpr auto alignment = D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT;
	const auto desc = CD3DX12_RESOURCE_DESC::Buffer((sizeof(SceneData) + alignment - 1) & ~(static_cast<size_t>(alignment) - 1));
	if (FAILED(g_app->GetDevice()->CreateCommittedResource(
		&heap, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ,
		nullptr, IID_PPV_ARGS(&_sceneBuffer)))) {
		throw std::runtime_error("Failed to create camera constant buffer");
	}

	void* data = nullptr;
	const D3D12_RANGE readRange{ 0, 0 };
	if (FAILED(_sceneBuffer->Map(0, &readRange, &data))) {
		throw std::runtime_error("Failed to map camera constant buffer");
	}
	_sceneData = static_cast<SceneData*>(data);

	_boundingSphere.Center = XMFLOAT3{ 0.0f, 0.0f, 0.0f };
	_boundingSphere.Radius = 5.0f;

}

void BattleCamera::BattleStartUpdate(BattlePlayer& player) {
	if (isRotated == false)
	{
		UpdateRotation();
	}

	XMVECTOR target = XMLoadFloat3(&player.GetPosition());
	constexpr float distance = 140.0f; // カメラとモデルの距離 パラメーター
	target = XMVectorAdd(target, XMVectorSet(0.0f, 130.0f, 0.0f, 0.0f)); 
	const float cosPitch = std::cos(_startPitch);
	const XMVECTOR forward = XMVectorSet(cosPitch * std::sin(_startYaw), std::sin(_startPitch), cosPitch * std::cos(_startYaw), 0.0f);
	const XMVECTOR eye = XMVectorSubtract(target, XMVectorScale(forward, distance));
	XMStoreFloat3(&_sceneData->eye, eye);
	_boundingSphere.Center = XMFLOAT3{ _sceneData->eye.x, _sceneData->eye.y, _sceneData->eye.z };
	
	_sceneData->view = XMMatrixLookAtLH(XMLoadFloat3(&_sceneData->eye), target, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
	const auto width = g_app->GetWindowWidth();
	const auto height = g_app->GetWindowHeight();
	const float aspect = width && height ? static_cast<float>(width) / height : 1.0f;
	_sceneData->proj = XMMatrixPerspectiveFovLH(XM_PIDIV2, aspect, 0.1f, 10000.0f);
}

void BattleCamera::UpdateRotation()
{
	constexpr float addYaw = 0.01f; // 回転速度の調整
	constexpr float maxYaw = -XM_2PI; // 2πラジアン（360度）
	_startYaw -= addYaw;
	if (_startYaw <= maxYaw) {
		isRotated = true;
		_startToDefaultPos = _sceneData->eye;
		constexpr float distance = 150.0f; // カメラとモデルの距離 パラメーター
		const XMVECTOR forward = XMVectorSet(std::cos(_defaultPitch) * std::sin(_defaultYaw), std::sin(_defaultPitch), std::cos(_defaultPitch) * std::cos(_defaultYaw), 0.0f);
		XMVECTOR eye = XMVectorSubtract(XMLoadFloat3(&_sceneData->eye), XMVectorScale(forward, distance));
		XMVectorAdd(eye, XMVectorSet(150.0f, 0.0f, 0.0f, 0.0f)); //手動で位置を右側に調整
		XMStoreFloat3(&_endToDefaultPos, eye);
	}
}

void BattleCamera::ToDefaultPos(BattlePlayer& player) {
	float deltaTime = Update_DeltaTimeCalc();

	_currentTransitionTime += deltaTime / _transitionDuration;
	const float t = std::clamp(_currentTransitionTime, 0.0f, 1.0f); 
	
	const XMVECTOR playerPos = XMLoadFloat3(&player.GetPosition());

	const XMVECTOR endEye = XMVectorAdd(playerPos, XMVectorSet(150.0f, 200.0f, -250.0f, 0.0f));
	const XMVECTOR endTarget = XMVectorAdd(playerPos, XMVectorSet(120.0f, 130.0f, 300.0f, 0.0f));

	const XMVECTOR startTarget = XMVectorAdd(playerPos, XMVectorSet(0.0f, 130.0f, 0.0f, 0.0f));

	const XMVECTOR eye = XMVectorLerp(XMLoadFloat3(&_startToDefaultPos), endEye, t);
	const XMVECTOR target = XMVectorLerp(startTarget, endTarget, t);

	XMStoreFloat3(&_sceneData->eye, eye);
	_boundingSphere.Center = _sceneData->eye;
	_sceneData->view = XMMatrixLookAtLH(eye, target, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));

	const auto width = g_app->GetWindowWidth();
	const auto height = g_app->GetWindowHeight();
	const float aspect = width && height ? static_cast<float>(width) / height : 1.0f;
	_sceneData->proj = XMMatrixPerspectiveFovLH(XM_PIDIV2, aspect, 0.1f, 10000.0f);

	if (_currentTransitionTime >= 1.0f) {
		isDefault = true;
		XMStoreFloat3(&_eyeOffset, XMVectorSubtract(eye, playerPos));
		_forward = XMVector3Normalize(XMVectorSubtract(target, eye));
	}
}


void BattleCamera::DefaultUpdate(BattlePlayer& player) {
	const XMVECTOR playerPos = XMLoadFloat3(&player.GetPosition());


	XMVECTOR eye = XMVectorAdd(playerPos, XMLoadFloat3(&_eyeOffset));
	XMStoreFloat3(&_sceneData->eye, eye);

	XMVECTOR target = XMVectorAdd(eye, _forward);

	_boundingSphere.Center = _sceneData->eye;
	_sceneData->view = XMMatrixLookAtLH(XMLoadFloat3(&_sceneData->eye), target, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));

	const auto width = g_app->GetWindowWidth();
	const auto height = g_app->GetWindowHeight();
	const float aspect = width && height ? static_cast<float>(width) / height : 1.0f;
	_sceneData->proj = XMMatrixPerspectiveFovLH(XM_PIDIV2, aspect, 0.1f, 10000.0f);
	
}

void BattleCamera::UpdateForPlayer(BattlePlayer& player) {
	if(isRotated == false) {
		BattleStartUpdate(player);
	} 
	else if(isDefault == false) {
		ToDefaultPos(player);
	} 
	else {
		DefaultUpdate(player);
	}
}

void BattleCamera::UpdateForEnemy(BattleEnemy& enemy) {
	BattlePlayer* test = enemy.GetTargetPlayer();
	if (test == nullptr) assert(0);
	const XMVECTOR playerPos = XMLoadFloat3(&enemy.GetTargetPlayer()->GetPosition());

	XMVECTOR eye = XMVectorAdd(playerPos, XMLoadFloat3(&_eyeOffset));
	XMStoreFloat3(&_sceneData->eye, eye);

	XMVECTOR target = XMVectorAdd(eye, _forward);

	_boundingSphere.Center = _sceneData->eye;
	_sceneData->view = XMMatrixLookAtLH(XMLoadFloat3(&_sceneData->eye), target, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));

	const auto width = g_app->GetWindowWidth();
	const auto height = g_app->GetWindowHeight();
	const float aspect = width && height ? static_cast<float>(width) / height : 1.0f;
	_sceneData->proj = XMMatrixPerspectiveFovLH(XM_PIDIV2, aspect, 0.1f, 10000.0f);
}

float BattleCamera::Update_DeltaTimeCalc() {
	const auto now = std::chrono::steady_clock::now();
	const float deltaTime = std::clamp(std::chrono::duration<float>(now - _previousUpdate).count(), 0.0f, 0.1f);
	_previousUpdate = now;
	return deltaTime;
}

void BattleCamera::Draw() {
	g_app->GetCmdList()->SetGraphicsRootConstantBufferView(2, _sceneBuffer->GetGPUVirtualAddress());
}