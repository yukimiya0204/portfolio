#pragma once

#include "struct.h"
#include <d3dx12.h>

class BackGroundUI;
class AvatorUI;
class BarUI;

class PlayerStatusUI
{
private:
	static HRESULT result;
	int _index;
	Status* _status;	

	std::unique_ptr<BackGroundUI> _backGroundUI;
	std::unique_ptr<AvatorUI> _avatorUI;
	std::unique_ptr<BarUI> _hpBarUI;
    std::unique_ptr<BarUI> _epBarUI;

public:
	PlayerStatusUI(int index, Status* status);
	~PlayerStatusUI();
	void Init();
	void Update();
	void Draw();
	void Terminate();
};