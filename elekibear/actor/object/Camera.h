#pragma once

#include "common/struct.h"

#include <DirectXMath.h>
#include <DirectXCollision.h>
#include <d3d12.h>
#include <wrl.h>

class Cylinder;
class FBXModel;
class Player;

class Camera
{
private:
    Microsoft::WRL::ComPtr<ID3D12Resource> _sceneBuffer;
    SceneData* _sceneData = nullptr;
    float _yaw = 0.0f;
    float _pitch = -DirectX::XM_PIDIV4 / 2.0f;
    float _dx = 0.0f;
    float _dy = 0.0f;

    float thread = 1.0f;

    BoundingSphere _boundingSphere;

    void UpdateRotation();

public:
    Camera();
    ~Camera();
    void AddMouseDelta(float dx, float dy);
    void Update();
    void Follow(const Player& player);
    void Bind() const;
    float GetYaw() const { return _yaw; }

	XMFLOAT3 GetEyePos() const { return _sceneData->eye; }
    XMFLOAT3 GetPushCameraPoint(const BoundingBox& actor, float offset);
};