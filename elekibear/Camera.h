#pragma once

#include "common/struct.h"

#include <DirectXMath.h>
#include <d3d12.h>
#include <wrl.h>

class Cylinder;
class PMDModel;
class FBXModel;

class Camera
{
private:
    Microsoft::WRL::ComPtr<ID3D12Resource> _sceneBuffer;
    SceneData* _sceneData = nullptr;
    float _yaw = 0.0f;
    float _pitch = -DirectX::XM_PIDIV4 / 2.0f;
    float _dx = 0.0f;
    float _dy = 0.0f;

public:
    Camera();
    void AddMouseDelta(float dx, float dy);
    void UpdateRotation();
    void Follow(const Cylinder& player);
    void Follow(const PMDModel& model);
    void Follow(const FBXModel& fbxModel);
    void Bind() const;
    float GetYaw() const { return _yaw; }
};
