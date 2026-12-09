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

	XMVECTOR _forward;
	XMVECTOR _right;

	//èÛë‘ÉtÉâÉO
	bool isMoving;
	bool isAttacking;

	//ä÷êî
	void Init_LoadModel(AssimpLoader& loader, FileMap::Character& character);
	void Init_LoadModelAnim(AssimpLoader& loader);
	void Init_BonePallete();

	void Update_InitFlag();
	float Update_DeltatimeCalc();
	void Update_CameraVec(float cameraYaw);
	void Update_Position(XMVECTOR move);
	void Update_PunchAnim(float deltaTime);
	void Update_RunAnim(float deltaTime);
	void Update_WalkAnim(float deltaTime);
	void Update_StandAnim(float deltaTime);
	void Update_Gravity(float deltaTime);

	void Draw_Model();


public:
	Player(FileMap::Character character);
	~Player();
	void Init(FileMap::Character character) override;
	void Update(float cameraYaw) override;
	void Draw() override;
	
	void SetTargeting(bool targeting) { isTargeting = targeting; }
	void SetTargetEnemy(Enemy* enemy) { _targetEnemy = enemy; }
};
