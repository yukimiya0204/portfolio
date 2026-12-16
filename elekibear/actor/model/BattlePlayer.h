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
	size_t _emoteCount = 2;  //後でパラメータ
	//状態フラグ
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
	void Update_StandAnim(float deltaTime);
	void Update_Gravity(float deltaTime);

	void Update_Emote(float deltaTime);
	void Update_Skill(float deltaTime);
	void Update_Magic(float deltaTime);

	void Update_SkillFinished(); //277 ~ 294
	void Update_MagicFinished(); //317 ~ 349
	void Update_TargetDead(); //333 ~ 347
	void Update_RotToTargetAndMove(); //253 ~ 267

	void Update_StatusAndTargetEnemy(); //133 ~ 142 バックエンド
	void Update_ActAnimation(); //144 ~ 153 アニメーション実行
	void Update_ActReservation(bool isADonw, bool isDDown); //116  ~ 128
	void Update_Emote(float deltTime); //84 ~ 96
	
	void Draw_Model();


public:
	BattlePlayer();
	~BattlePlayer();
  void Init(FileMap::Player character, PlayerBattleCpuData cpuData, int index) ;
	void Update() ;
	void Draw() override;

	void SetCanAct(bool canAct) { this->canAct = canAct; }

	BattleEnemy* GetTargetEnemy() const { return _targetEnemy; }
	int& GetTargetEnemyIndex() { return _targetEnemyIndex; }
	bool GetIsAttacking() const { return isEAttacking || isQAttacking; }
	bool GetCanDamage() const { return canDamage; }
	bool* GetCanAct()  { return &canAct; }
	XMFLOAT3 GetHowMoved() const { return _howMoved; }
	Status& GetStatus() { return _status; }
};
