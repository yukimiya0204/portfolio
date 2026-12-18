#pragma once

#include "FBXModel.h"
#include "Timer.h"

#include <memory>

class BattleEnemy;
class Skill;
class Magic;

class BattlePlayer : public FBXModel
{
private:
	static HRESULT result;
	FileMap::Player _id;
	float _yaw = 0.0f;

	bool canAct = false;
	bool isTargeting = false;
	bool canDamage = false;
	BattleEnemy* _targetEnemy = nullptr;
	int _targetEnemyIndex;
	int _playerIndex;

	XMVECTOR _forward;
	XMVECTOR _right;

	Clip _clipEmote;
	Clip _clipDead;
	size_t _emoteCount = 2;  //後でパラメータ
	//状態フラグ
	bool isDeadStarted = false;
	bool isAlive = true;
	bool canEmote = true;
	bool isEmoting = false;

	bool wasADown = false;
	bool wasDDown = false;
	bool wasEDown = false;
	bool wasQDown = false;

	bool isSelectingTarget = false;
	bool isEAttacking = false;
	bool isQAttacking = false;
	bool isAttackFinished = false;

	XMFLOAT3 _homePosition = {0.0f, 0.0f, 0.0f};
	XMFLOAT3 _howMoved = { 0.0f, 0.0f, 0.0f };

	Status _status;
	Skill* _skill;
	Magic* _magic;

	Timer* _timer;
	

	//関数
   void Init_LoadModel(AssimpLoader& loader, FileMap::Player& character);
	void Init_BonePallete();
	void Init_Status();

	float Update_DeltatimeCalc();
	void Update_CameraVec(float cameraYaw);
	void Update_RotToTarget();
	void Update_Position(XMVECTOR move, float speed, float deltaTime);
	void Update_DeadAnim(float deltaTime);
	void Update_StandAnim(float deltaTime);
	void Update_Gravity(float deltaTime);

	void Update_Emote(float deltaTime);
	void Update_Skill(float deltaTime);
	void Update_Magic(float deltaTime);

	void Update_RefreshTarget();

	void Draw_Model();


public:
	BattlePlayer();
	~BattlePlayer();
	void Init(FileMap::Player character, PlayerBattleCpuData cpuData, int index) ;
	void Update() ;
	void Draw() override;

	void SetCanAct(bool canAct) { this->canAct = canAct; }

	FileMap::Player GetId() const { return _id; }
	BattleEnemy* GetTargetEnemy() const { return _targetEnemy; }
	int& GetTargetEnemyIndex() { return _targetEnemyIndex; }
	int GetPlayerIndex() const { return _playerIndex; }
	bool GetIsAlive() const { return isAlive; }
	bool GetIsAttacking() const { return isEAttacking || isQAttacking; }
	bool GetCanDamage() const { return canDamage; }
	bool* GetCanAct()  { return &canAct; }
	XMFLOAT3 GetHowMoved() const { return _howMoved; }
	Status& GetStatus() { return _status; }
	void SetTargetEnemy(BattleEnemy* targetEnemy) { _targetEnemy = targetEnemy; }
	void SetNullTargetEnemy() { _targetEnemy = nullptr; }
	void SetIsAlive(bool alive) { isAlive = alive; }
};
