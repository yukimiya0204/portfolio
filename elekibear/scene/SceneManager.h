#pragma once

#include <memory>

class BattleScene;
class GameStartScene;
class GameEndScene;
class LoadingScene;
class MenuScene;
class SettingsScene;

class SceneManager
{
private:
	std::unique_ptr<BattleScene> _battleScene;
	std::unique_ptr<GameStartScene> _gameStartScene;
	std::unique_ptr<GameEndScene> _gameEndScene;
	std::unique_ptr<LoadingScene> _loadingScene;
	std::unique_ptr<MenuScene> _menuScene;
	std::unique_ptr<SettingsScene> _settingsScene;

	bool _isBattleSceneActive = false;
	bool _isGameStartSceneActive = false;
	bool _isGameEndSceneActive = false;
	bool _isLoadingSceneActive = false;
	bool _isMenuSceneActive = false;
	bool _isSettingsSceneActive = false;

	bool* GetActiveSceneFlag();
	void SwitchScene(bool& nextSceneFlag);

public:
	SceneManager();
	~SceneManager();

	void Init(); 

	void MoveToBattleScene();
	void MoveToGameStartScene();
	void MoveToGameEndScene();
	void MoveToLoadingScene();
	void MoveToMenuScene();
	void MoveToSettingsScene();

	bool IsBattleSceneActive() const { return _isBattleSceneActive; }
	bool IsGameStartSceneActive() const { return _isGameStartSceneActive; }
	bool IsGameEndSceneActive() const { return _isGameEndSceneActive; }
	bool IsLoadingSceneActive() const { return _isLoadingSceneActive; }
	bool IsMenuSceneActive() const { return _isMenuSceneActive; }
	bool IsSettingsSceneActive() const { return _isSettingsSceneActive; }

	BattleScene* GetBattleScene() { return _battleScene.get(); }
	GameStartScene* GetGameStartScene() { return _gameStartScene.get(); }
	GameEndScene* GetGameEndScene() { return _gameEndScene.get(); }
	LoadingScene* GetLoadingScene() { return _loadingScene.get(); }
	MenuScene* GetMenuScene() { return _menuScene.get(); }
	SettingsScene* GetSettingsScene() { return _settingsScene.get(); }

	void Terminate();

};

extern SceneManager* g_sceneManager; //ÉOÉçÅ[ÉoÉãïœêî

