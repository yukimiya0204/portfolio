#pragma once

#include "FBXModel.h"

class Enemy : public FBXModel
{
private:
	static HRESULT result;
	float _verticalSpeed = 0.0f;
	float _yaw = 0.0f;

public:
	Enemy(FileMap::Character character);
	~Enemy();
	void Init(FileMap::Character character) override;
	void Update(float cameraYaw) override;
	void Draw() override;
};