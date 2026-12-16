#pragma once

#include "UI.h"
#include "struct.h"

class BackGroundUI;

class AvatorUI : public UI
{
private:
	XMFLOAT2 avatorSize = {0.0f, 0.0f};
	RECT avatorRect = { 0, 0, 0, 0 };

	std::string _fileName;
	int _index;

	BackGroundUI* _backGroundUI;

	HRESULT CreateVertexView() override;
	void Update_Rect()override;

public:
	AvatorUI(int index, std::string fileName, BackGroundUI* backGroundUI);
	~AvatorUI();

	void Init();
	void Update();
	void Draw();
	void Terminate();
};