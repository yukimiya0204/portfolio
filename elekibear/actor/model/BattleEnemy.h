#pragma once

#include "FBXModel.h"

class Skill;
class BattlePlayer;

class BattleEnemy : public FBXModel
{
private:
	static HRESULT result;
	FileMap::Enemy _id;
	float _verticalSpeed = 0.0f;
	float _yaw = 0.0f;

	BattlePlayer* _targetPlayer = nullptr;
	
	bool isAlive = true;	
	bool canAct = false;
	bool isAttacking = false;
	bool canDamage = false;
	bool isTargeting = false;

	float _height = 0.0f;
	float _width = 0.0f;
    float _scale = 1.3f;

	bool isAttackFinished = false;


	XMFLOAT3 _homePosition = { 0.0f, 0.0f, 0.0f };
	float _homeYaw = 0.0f;


	Status _status;
	Skill* _skill;

	void Init_BonePallete();
	float Update_DeltatimeCalc();
	void Update_Skill(float deltaTime);
	void Update_StandAnim(float deltaTime);
	void Update_Gravity(float deltaTime);
	void Update_ActReservation();
	void Draw_Model();

public:
	BattleEnemy();
	~BattleEnemy();
	void Init(FileMap::Enemy character, EnemyBattleCpuData cpuData, int index);
	void Init(FileMap::Enemy character) override;
	void Update(float cameraYaw) override;
	void Draw() override;


	FileMap::Enemy GetId() const { return _id; }
	bool GetIsAlive() const { return isAlive; }
	bool* GetCanAct() { return &canAct; }
	float GetHeight() const { return _height; }
	Status& GetStatus() { return _status; }
	BattlePlayer* GetTargetPlayer() const { return _targetPlayer; }
	void SetTargetPlayer(BattlePlayer* targetPlayer) { _targetPlayer = targetPlayer; }
	void SetNullTargetPlayer() { _targetPlayer = nullptr; }
	void SetCanAct(bool canAct) { this->canAct = canAct; }
	void SetTargeting(bool targeting) { isTargeting = targeting; }
	void SetIsAlive(bool alive) { isAlive = alive; }
};
