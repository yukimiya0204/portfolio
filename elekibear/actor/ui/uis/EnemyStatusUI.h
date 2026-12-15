#pragma once

#include "struct.h"
#include <d3dx12.h>


class EnemyBarUI;

class EnemyStatusUI
{
private:
	static HRESULT result;
	EnemyBarUIInfo _info;
	Status* _status;
	SceneData* _sceneData;

	std::unique_ptr<EnemyBarUI> _hpBarUI;

public:
	EnemyStatusUI(EnemyBarUIInfo enemyStatusUIInfo, Status* status, SceneData* sceneData);
	~EnemyStatusUI();
	void Init();
	void Update();
	void Draw();
	void Terminate();
};