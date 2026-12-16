#pragma once

#include "common/struct.h"

#include <DirectXMath.h>
#include <DirectXCollision.h>
#include <d3d12.h>
#include <wrl.h>
#include <chrono>

class FBXModel;
class Player;

class Camera
{
private:
    float _yaw = 0.0f;
    float _pitch = -DirectX::XM_PIDIV4 / 2.0f;
    float _dx = 0.0f;
    float _dy = 0.0f;

    float thread = 1.0f;

	
    BoundingSphere _boundingSphere;

    void UpdateRotation();

    //ä÷êî
	void Follow_CameraPosCalc(const Player& player, XMVECTOR& target);
	void Follow_CameraCollisionCheck();

protected:
    Microsoft::WRL::ComPtr<ID3D12Resource> _sceneBuffer;
    std::chrono::steady_clock::time_point _previousUpdate = std::chrono::steady_clock::now();
    SceneData* _sceneData = nullptr;
public:
    Camera();
    ~Camera();
    void AddMouseDelta(float dx, float dy);
    void Update();
    void Follow(const Player& player);
    void Draw() const;
    float GetYaw() const { return _yaw; }
    virtual void UpdateViewProj(XMVECTOR target);


	XMFLOAT3& GetEyePos() const { return _sceneData->eye; }
	XMMATRIX& GetViewMatrix() const { return _sceneData->view; }
	XMMATRIX& GetProjectionMatrix() const { return _sceneData->proj; }
	SceneData* GetSceneData() const { return _sceneData; }
    XMFLOAT3 GetPushCameraPoint(const BoundingBox& actor, float offset);
};