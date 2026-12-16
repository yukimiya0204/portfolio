#pragma once

#include "FBXModel.h"
#include "DirectXMath.h"

#include <memory>

using namespace DirectX;

class Focus;
class Enemy;

class Player : public FBXModel
{
private:
	static HRESULT result;
    FileMap::Player _characterId;
	float _yaw = 0.0f;

	const float speed = 100.0f; 
	const float speedMulti = 4.0f;

	Clip _clipWalk;
	Clip _clipRun;
	Clip _clipPunch;

	bool isTargeting = false;
	Enemy* _targetEnemy = nullptr;

	XMVECTOR _forward;
	XMVECTOR _right;

	XMFLOAT3 _previousPos = { 0.0f, 0.0f, 0.0f };

	//èÛë‘ÉtÉâÉO
	bool isMoving = false;
	bool isRunning = false;

	bool isPunching = false;
	bool wasSpaceDown = false;
	bool isAttackFinished = false;

	//ä÷êî
   void Init_LoadModel(AssimpLoader& loader, FileMap::Player& character);
	void Init_LoadModelAnim(AssimpLoader& loader);
	void Init_BonePallete();

	void Update_InitFlag();
	float Update_DeltatimeCalc();
	void Update_CameraVec(float cameraYaw);
	void Update_Position(XMVECTOR move, float speed, float deltaTime);
	void Update_DecideAnimation(float deltaTime, XMVECTOR move);
	void Update_PunchAnim(float deltaTime);
	void Update_PunchReservation(bool isSpaceDown);
	void Update_RunAnim(float deltaTime);
	void Update_WalkAnim(float deltaTime);
	void Update_StandAnim(float deltaTime);
	void Update_Gravity(float deltaTime);
	void Update_CheckXZCollision();

	void Draw_Model();


public:
    Player(FileMap::Player character, PlayerCpuData cpuData);
	~Player();
 void Init(FileMap::Player character, PlayerCpuData cpuData);
	void Update(float cameraYaw) override;
	void Draw() override;
	
	void SetTargeting(bool targeting) { isTargeting = targeting; }
	void SetTargetEnemy(Enemy* enemy) { _targetEnemy = enemy; }

	bool GetIsTargeting() const { return isTargeting; }
	bool GetIsAttackFinished() { bool out = isAttackFinished; isAttackFinished = false; return out; }
	bool GetIsPunching() const { return isPunching; }
	Enemy* GetTargetEnemy() const { return _targetEnemy; }
	
	//Id
    FileMap::Player GetCharacterId() const { return _characterId; }	
};
