#pragma once

#include <Windows.h>
#include <hidusage.h>
#include <tchar.h>
#include <string>
#include <memory>

#include "common/struct.h"

class Application;
class Pipeline;
class Actor;

class Scene;
class SceneManager;

class CollisionManager;

class WinApplication
{
private:
	HWND _hwnd;
	WNDCLASSEX _windowClass;
	RECT winRect;
	
	Application* _app;
	SceneManager* _sceneManager;
	CollisionManager* _collisionManager;


	//ウィンドウサイズ・名前
	Screen _screen{ 1280, 720 };

	std::wstring _windowTitle = L"Game";

	//ゲーム用ウィンドウ作成
	void CreateGameWindow(HWND& hwnd, WNDCLASSEX& windowClass);
	//マウス登録
	void InitMouse(HWND& hwnd);

	
	WinApplication();
	~WinApplication(); 
	WinApplication(const WinApplication&) = delete;
	void operator=(const WinApplication&) = delete;
public:
	bool Init();
	void Update();
	void Run();
	void Terminate();

	//Get関数
	static WinApplication& GetInstance(); //シングルトンのインスタンスを取得する
    unsigned int GetWindowWidth() const { return _screen.width; }
	unsigned int GetWindowHeight() const { return _screen.height; }

	SceneManager* GetSceneManager() { return _sceneManager; }
};