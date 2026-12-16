#pragma once

#include "Camera.h"
class Enemy;
class Player;
class BattlePlayer;
class BattleEnemy;

using namespace DirectX;

class BattleCamera : public Camera
{
private:
	float _defaultYaw = -XM_PIDIV2 * 1.3f;
	float _defaultPitch = -XM_PIDIV4 / 4.0;
	XMFLOAT3 _startToDefaultPos;
	XMFLOAT3 _endToDefaultPos;
	float _transitionDuration = 1.0f; // 補間の時間（秒）
	float _currentTransitionTime = 0.0f; // 現在の補間時間
	float _currentTargetX = 0.0f; // 現在の目標のX座標

	XMVECTOR _forward;		// 視線の向き（単位ベクトル）。変えない
	XMFLOAT3 _eyeOffset;	// プレイヤーから見たカメラの相対位置

	float _startYaw = -XM_PIDIV2;
	float _startPitch = 0;

	float thread = 1.0f;

	bool isRotated = false;
	bool isDefault = false;
	

	BoundingSphere _boundingSphere;
public:
	BattleCamera();
	~BattleCamera();
	void Init(BattlePlayer& player);
	void BattleStartUpdate(BattlePlayer& player);
	void UpdateRotation();
	float Update_DeltaTimeCalc();

	void ToDefaultPos(BattlePlayer& player);
	void DefaultUpdate(BattlePlayer& player);

	void UpdateForPlayer(BattlePlayer& player);
	void UpdateForEnemy(BattleEnemy& enemy);

	void UpdateViewProj(XMVECTOR target) override;

	void Draw();

	bool GetIsDefault() const { return isDefault; }

};