#include "Application.h"
#include "Camera.h"
#include "Cylinder.h"
#include "pmd/Model.h"
#include "fbx/FBXModel.h"

#include <algorithm>
#include <cmath>
#include <stdexcept>

using namespace DirectX;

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
}

void Camera::AddMouseDelta(float dx, float dy)
{
    _dx += dx;
    _dy += dy;
}

void Camera::UpdateRotation()
{
    constexpr float sensitivity = 0.0025f;
    _yaw = XMScalarModAngle(_yaw + _dx * sensitivity);
	_pitch = std::clamp(_pitch - _dy * sensitivity, -XM_PIDIV2 + 0.01f, 0.15f); // -89.4 から 8.6 度の範囲に制限
    _dx = _dy = 0.0f;
}

void Camera::Follow(const Cylinder& player)
{
	constexpr float distance = 6.0f; // カメラとプレイヤーの距離
    const XMVECTOR target = XMVectorAdd(XMLoadFloat3(&player.GetPosition()), XMVectorSet(0.0f, 1.5f, 0.0f, 0.0f));
    const float cosPitch = std::cos(_pitch);
    const XMVECTOR forward = XMVectorSet(cosPitch * std::sin(_yaw), std::sin(_pitch), cosPitch * std::cos(_yaw), 0.0f);
    const XMVECTOR eye = XMVectorSubtract(target, XMVectorScale(forward, distance));

    _sceneData->view = XMMatrixLookAtLH(eye, target, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
    XMStoreFloat3(&_sceneData->eye, eye);
    const auto width = g_app->GetWindowWidth();
    const auto height = g_app->GetWindowHeight();
    const float aspect = width && height ? static_cast<float>(width) / height : 1.0f;
    _sceneData->proj = XMMatrixPerspectiveFovLH(XM_PIDIV2, aspect, 0.1f, 1000.0f);
}

void Camera::Follow(const Model& model)
{
    constexpr float distance = 28.0f; // カメラとモデルの距離
    const XMVECTOR target = XMLoadFloat3(&model.GetPosition());
    const float cosPitch = std::cos(_pitch);
    const XMVECTOR forward = XMVectorSet(cosPitch * std::sin(_yaw), std::sin(_pitch), cosPitch * std::cos(_yaw), 0.0f);
    const XMVECTOR eye = XMVectorSubtract(target, XMVectorScale(forward, distance));
    _sceneData->view = XMMatrixLookAtLH(eye, target, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
    XMStoreFloat3(&_sceneData->eye, eye);
    const auto width = g_app->GetWindowWidth();
    const auto height = g_app->GetWindowHeight();
    const float aspect = width && height ? static_cast<float>(width) / height : 1.0f;
    _sceneData->proj = XMMatrixPerspectiveFovLH(XM_PIDIV2, aspect, 0.1f, 1000.0f);
}

void Camera::Follow(const FBXModel& fbxModel)
{
    constexpr float distance = 300.0f; // カメラとモデルの距離
    const XMVECTOR target = XMLoadFloat3(&fbxModel.GetPosition());
    const float cosPitch = std::cos(_pitch);
    const XMVECTOR forward = XMVectorSet(cosPitch * std::sin(_yaw), std::sin(_pitch), cosPitch * std::cos(_yaw), 0.0f);
    const XMVECTOR eye = XMVectorSubtract(target, XMVectorScale(forward, distance));
    _sceneData->view = XMMatrixLookAtLH(eye, target, XMVectorSet(0.0f, 1.0f, 0.0f, 0.0f));
    XMStoreFloat3(&_sceneData->eye, eye);
    const auto width = g_app->GetWindowWidth();
    const auto height = g_app->GetWindowHeight();
    const float aspect = width && height ? static_cast<float>(width) / height : 1.0f;
    _sceneData->proj = XMMatrixPerspectiveFovLH(XM_PIDIV2, aspect, 0.1f, 1000.0f);
}

void Camera::Bind() const
{
    g_app->GetCmdList()->SetGraphicsRootConstantBufferView(2, _sceneBuffer->GetGPUVirtualAddress());
}
