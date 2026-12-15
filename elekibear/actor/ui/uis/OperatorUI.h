#pragma once

#include <vector>

#include "struct.h"

class OperationUI;

class OperatorUI
{
private:
	std::vector<OperationUI*> _operations;

public:
	void Init(SceneType type);
	void Update();
	void Draw();
	void Terminate();
};