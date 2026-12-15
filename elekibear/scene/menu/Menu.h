#pragma once
#include "common/struct.h"

#include <DirectXMath.h>
#include <DirectXTex.h>
#include <string>
#include <memory>

using namespace DirectX;

class Botton;

class Menu
{
private:
	static HRESULT result;
	
	BottonInfo startBotton;
	BottonInfo settingBotton;
	BottonInfo exitBotton;
	BottonInfo titleImage;
	float blankSpace = 30.0f; //ボタンの間隔


	std::unique_ptr<Botton> _startBotton;
	std::unique_ptr<Botton> _settingBotton;
	std::unique_ptr<Botton> _exitBotton;
	std::unique_ptr<Botton> _titleImage;

	XMFLOAT2 mousePos; // マウスの座標

	void LayoutBottons();
public:
    Menu();
	~Menu();
	void Init();
	void Update();
	void Draw();
	void Terminate();
	static HRESULT GetResult() { return result; }

	Botton& GetStartBotton() { return *_startBotton; }
	Botton& GetSettingBotton() { return *_settingBotton; }
	Botton& GetExitBotton() { return *_exitBotton; }

	void SetMousePos(XMFLOAT2 mousePos);

};