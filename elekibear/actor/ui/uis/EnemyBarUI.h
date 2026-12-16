#pragma once

#include "UI.h"
#include "struct.h"	

#include <DirectXMath.h>

using namespace DirectX;

class EnemyBarUI : public UI
{
private:
	float _percentage = 1.0f;
	float* _current;
	float* _max;

	float _sizeX;
	float _sizeY;

	EnemyBarUIInfo _info;
	XMFLOAT2 leftRight;
	XMFLOAT2 topBottom;
	
	SceneData* _sceneData = nullptr;
	Status* _status = nullptr;

	HRESULT CreateVertexView() override;
	HRESULT CreateIndexView() override;
	void Update_Rect() override;


public:
	EnemyBarUI(EnemyBarUIInfo info, float* current, float* max, SceneData* sceneData);
	~EnemyBarUI();
	void Init();
	void Update();
	void Draw();
	void Terminate();
};