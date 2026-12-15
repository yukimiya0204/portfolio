#pragma once

#include "Actor.h"

class BattlePlayer;
class BattleEnemy;
class BattleCamera;
class BaseTex;

class BattleFocus : public Actor
{
private:
	BattlePlayer& _player;
	BattleCamera& _camera;
	BattleEnemy* _targetEnemy = nullptr;
	XMVECTOR _targetDirection = XMVectorZero();

	int _targetEnemyIndex = 0;

	void CreateVertexView() override;
	void CreateIndexView() override;
	void CreateWorldView() override;
	void DescriptorHeapInit() override;

public:
	BattleFocus(BattlePlayer& player, BattleCamera& camera);
	~BattleFocus();
	void Init();
	void Update(int index);
	void Draw();

	BattleEnemy* GetTargetEnemy() const { return _targetEnemy; }
	XMVECTOR GetTargetDirection() const { return _targetDirection; }
	BattleFocus& GetInstance() { return *this; }
};