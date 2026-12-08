#pragma once
#include "common/struct.h"

#pragma once
#include <Windows.h>
#include <tchar.h>
#include <d3d12.h>
#include <d3dx12.h>
#include <dxgi1_6.h>
#include <DirectXMath.h>
#include <vector>
#include <map>
#include <d3dcompiler.h>
#include <DirectXTex.h>
#include <wrl.h>
#include <string>
#include <memory>

#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")

using Microsoft::WRL::ComPtr;
using namespace DirectX;

class Botton;

class Menu
{
private:
	static HRESULT result;
	
	BottonInfo startBotton;
	BottonInfo settingBotton;
	BottonInfo exitBotton;
	float blankSpace = 30.0f; //ボタンの間隔


	std::unique_ptr<Botton> _startBotton;
	std::unique_ptr<Botton> _settingBotton;
	std::unique_ptr<Botton> _exitBotton;

	XMFLOAT2 mousePos; // マウスの座標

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