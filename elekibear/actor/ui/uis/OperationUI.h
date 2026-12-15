#pragma once

#include "UI.h"

#include <string>

class OperationUI : public UI
{
private:
	std::string _fileName;
	int _index = 0;
	float blank;

	float _opWidth = 0.0f;
	float _opHeight = 0.0f;

	HRESULT CreateVertexView() override;

public:
	OperationUI(std::string fileName, int index);
	~OperationUI();
	void Init();
	void Update();
	void Draw();
	void Terminate();
};