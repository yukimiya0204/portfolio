#include "Application.h"
#include "Camera.h"
#include "Actor.h"
#include "Player.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace DirectX;

static bool IsFinite3(const XMFLOAT3& v) {
    return std::isfinite(v.x) && std::isfinite(v.y) && std::isfinite(v.z);
}

Camera::Camera()
{
    const auto heap = CD3DX12_HEAP_PROPERTIES(D3D12_HEAP_TYPE_UPLOAD);
    constexpr auto alignment = D3D12_CONSTANT_BUFFER_DATA_PLACEMENT_ALIGNMENT;
    const auto desc = CD3DX12_RESOURCE_DESC::Buffer((sizeof(SceneData) + alignment - 1) & ~(static_cast<size_t>(alignment) - 1));
    if (FAILED(g_app->GetDevice()->CreateCommittedResource(
        &heap, D3D12_HEAP_FLAG_NONE, &desc, D3D12_RESOURCE_STATE_GENERIC_READ,
        nullptr, IID_PPV_ARGS(&_sceneBuffer)))) {
        throw std::runtime_error("Failed to create camera constant buffer");
    }

    void* data = nullptr;
    const D3D12_RANGE readRange{0, 0};
    if (FAILED(_sceneBuffer->Map(0, &readRange, &data))) {
        throw std::runtime_error("Failed to map camera constant buffer");
    }
    _sceneData = static_cast<SceneData*>(data);

    _boundingSphere.Center = XMFLOAT3{ 0.0f, 0.0f, 0.0f };
    _boundingSphere.Radius = 5.0f;
}

Camera::~Camera()
{

}

void Camera::AddMouseDelta(float dx, float dy)
{
    _dx += dx;
    _dy += dy;
}

void Camera::Update()
{
    UpdateRotation();
}

void Camera::UpdateRotation()
{
    constexpr float sensitivity = 0.0025f;
    _yaw = XMScalarModAngle(_yaw + _dx * sensitivity);
    _pitch = std::clamp(_pitch - _dy * sensitivity, -XM_PIDIV2 + 0.7f, 0.5f);
    _dx = _dy = 0.0f;
}

void Camera::UpdateViewProj(XMVECTOR target)
{
    _sceneData->view = XMMatrixLookAtLH(XMLoadFloat3(&_sceneData->eye), target, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));

    const auto width = g_app->GetWindowWidth();
    const auto height = g_app->GetWindowHeight();
    const float aspect = width && height ? static_cast<float>(width) / height : 1.0f;
    _sceneData->proj = XMMatrixPerspectiveFovLH(XM_PIDIV2, aspect, 0.1f, 10000.0f);
}


void Camera::Follow(const Player& fbxModel)
{
	XMVECTOR target = XMLoadFloat3(&fbxModel.GetPosition());
	Follow_CameraPosCalc(fbxModel, target);
	Follow_CameraCollisionCheck();

    _sceneData->view = XMMatrixLookAtLH(XMLoadFloat3(&_sceneData->eye), target, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));

    const auto width = g_app->GetWindowWidth();
    const auto height = g_app->GetWindowHeight();
    const float aspect = width && height ? static_cast<float>(width) / height : 1.0f;
    _sceneData->proj = XMMatrixPerspectiveFovLH(XM_PIDIV2, aspect, 0.1f, 10000.0f);
}


void Camera::Draw() const
{
    g_app->GetCmdList()->SetGraphicsRootConstantBufferView(2, _sceneBuffer->GetGPUVirtualAddress());
}

void Camera::Follow_CameraPosCalc(const Player& player, XMVECTOR& target) {
    constexpr float distance = 150.0f; // カメラとモデルの距離 パラメーター
    target = XMVectorAdd(target, XMVectorSet(0.0f, 120.0f, 0.0f, 0.0f)); // カメラの高さを調整
    const float cosPitch = std::cos(_pitch);
    const XMVECTOR forward = XMVectorSet(cosPitch * std::sin(_yaw), std::sin(_pitch), cosPitch * std::cos(_yaw), 0.0f);
    const XMVECTOR eye = XMVectorSubtract(target, XMVectorScale(forward, distance));

    XMStoreFloat3(&_sceneData->eye, eye);

    _boundingSphere.Center = XMFLOAT3{ _sceneData->eye.x, _sceneData->eye.y, _sceneData->eye.z };
}

void Camera::Follow_CameraCollisionCheck() {
    for (auto actor : g_app->GetActors()) {

        const BoundingBox& box = actor->GetBoundingBox();

        if (!IsFinite3(box.Center) || !IsFinite3(box.Extents)) {
            char buf[64];
            sprintf_s(buf, "[WARN] actor has NaN BoundingBox\n");
            OutputDebugStringA(buf);
            continue;                      // 壊れた box は、使わない
        }

        if (_boundingSphere.Intersects(actor->GetBoundingBox())) {
            const XMFLOAT3 push = GetPushCameraPoint(actor->GetBoundingBox(), 0.0f);
            _sceneData->eye.x += push.x;
            _sceneData->eye.y += push.y;
            _sceneData->eye.z += push.z;
            OutputDebugStringA("Camera pushed by actor\n");
            break;
        }
    }
}

XMFLOAT3 Camera::GetPushCameraPoint(const BoundingBox& actor, float offset) {

    const XMVECTOR cameraCenter = XMLoadFloat3(&_boundingSphere.Center);

	const XMVECTOR actorRadius = XMVectorAbs(XMLoadFloat3(&actor.Extents));

    const XMVECTOR min = XMLoadFloat3(&actor.Center) - actorRadius;
    const XMVECTOR max = XMLoadFloat3(&actor.Center) + actorRadius;

	//カメラの中心点とactorのAABBの最も近い点を求める
    const XMVECTOR closestPoint = XMVectorClamp(cameraCenter, min, max);

    //最短距離を計算
    XMVECTOR diff = cameraCenter - closestPoint;
    float distance = XMVectorGetX(XMVector3Length(diff));

    if (!(distance < _boundingSphere.Radius)) return { 0.0f, 0.0f, 0.0f };
    const float pushDistance = _boundingSphere.Radius - distance + offset;

    const XMVECTOR pushVector = XMVector3Normalize(diff) * pushDistance;
    XMFLOAT3 push;
    XMStoreFloat3(&push, pushVector);
    return push;
}
