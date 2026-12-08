#pragma once

#include "FBXModel.h"

#include <memory>

class Focus;
class Enemy;

class Player : public FBXModel
{
private:
	static HRESULT result;
	float _yaw = 0.0f;

	Clip _clipWalk;
	Clip _clipRun;
	Clip _clipPunch;

	bool isTargeting = false;
	Enemy* _targetEnemy = nullptr;
public:
	Player(FileMap::Character character);
	~Player();
	void Init(FileMap::Character character) override;
	void Update(float cameraYaw) override;
	void Draw() override;
	
	void SetTargeting(bool targeting) { isTargeting = targeting; }
	void SetTargetEnemy(Enemy* enemy) { _targetEnemy = enemy; }
};
