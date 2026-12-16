#pragma once

#include <directxmath.h>

#include "UI.h"
#include "struct.h"

class BackGroundUI : public UI
{
private:
	XMFLOAT2 backGroundSize = { 0.0f, 0.0f };
	float offsetX;
	float moveX;

	RECT backGroundRect = { 0, 0, 0, 0 };

	XMFLOAT4 color = { 0.0f, 0.0f, 0.0f, 0.7f };

	int _index;

	HRESULT CreateVertexView() override;
	HRESULT CreateIndexView() override;
	void Update_Rect() override;
public:
	BackGroundUI(int index);
	~BackGroundUI();

	void Init();
	void Update();
	void Draw();
	void Terminate();
	
	XMFLOAT2& GetBackGroundSize() { return backGroundSize; }
	RECT& GetBackGroundRect() { return backGroundRect; }
	float GetOffsetX() { return offsetX; }
	float GetMoveX() { return moveX; }
};