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
class MenuScene;
class SettingsScene;
class LoadingScene;
class GameStartScene;
class BattleScene;
class GameEndScene;

class WinApplication
{
private:
	HWND _hwnd;
	WNDCLASSEX _windowClass;
	RECT winRect;
	
	std::unique_ptr<Application> _app;
	std::unique_ptr<MenuScene> _menuScene;
	std::unique_ptr<SettingsScene> _settingsScene;
	std::unique_ptr<LoadingScene> _loadingScene;
	std::unique_ptr<GameStartScene> _gameStartScene;
	std::unique_ptr<BattleScene> _battleScene;
	std::unique_ptr<GameEndScene> _gameEndScene;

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


	MenuScene& GetMenuScene() { return *_menuScene; }
	SettingsScene& GetSettingsScene() { return *_settingsScene; }
	LoadingScene& GetLoadingScene() { return *_loadingScene; }
	GameStartScene& GetGameStartScene() { return *_gameStartScene; }
	BattleScene& GetBattleScene() { return *_battleScene; }
	GameEndScene& GetGameEndScene() { return *_gameEndScene; }

	BOOL _isMenuSceneActive = TRUE;
	BOOL _isSettingsSceneActive = FALSE;
	BOOL _isLoadingSceneActive = FALSE;
	BOOL _isGameStartSceneActive = FALSE;
	BOOL _isBattleSceneActive = FALSE;
	BOOL _isGameEndSceneActive = FALSE;
};