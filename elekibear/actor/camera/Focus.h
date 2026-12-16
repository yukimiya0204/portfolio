#pragma once

#include "Actor.h"

class Player;
class Enemy;
class BaseTex;
class Camera;

class Focus : public Actor
{
private:
	Player& _player;
	Camera& _camera;
	Enemy* _targetEnemy = nullptr;
	XMVECTOR _targetDirection = XMVectorZero();

	bool Targeting = false;
	const float maxDistance = 500.0f;

	void CreateVertexView() override;
	void CreateIndexView() override;
	void CreateWorldView() override;
	void DescriptorHeapInit() override;

	void Update_IsTargetingEnemy();
	void Update_SetFocusImage();

public:
	Focus(Player& player, Camera& camera);
	~Focus();
	void Init();
	void Update();
	void Draw();

	bool isTargeting() const { return Targeting; }
	Enemy* GetTargetEnemy() const { return _targetEnemy; }
	XMVECTOR GetTargetDirection() const { return _targetDirection; }
	Focus& GetInstance() { return *this; }
};