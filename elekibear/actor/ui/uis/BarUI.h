#pragma once

#include "UI.h"
#include "struct.h"	

#include <DirectXMath.h>

using namespace DirectX;

class BackGroundUI;

class BarUI : public UI
{
private:
	XMFLOAT2 _barSize = { 0.0f, 0.0f };
	float _percentage = 1.0f;
	float* _current;
	float* _max;

	bool _isHp; // true: HPバー, false: EPバー
	int _index;

	BackGroundUI* _backGroundUI = nullptr;

	RECT _rect = { 0, 0, 0, 0 };

	XMFLOAT4 _color = { 0.0f, 0.0f, 0.0f, 1.0f };
	XMFLOAT4 _backGroundColor = { 0.0f, 0.0f, 0.0f, 1.0f };

	Status* _status = nullptr;

	HRESULT CreateVertexView() override;
	HRESULT CreateIndexView() override;
	void Update_Rect() override;

public:
	BarUI(int index, float* current, float* max, bool isHp, BackGroundUI* backGroundUI);
	~BarUI();
	void Init();
	void Update();
	void Draw();
	void Terminate();
};