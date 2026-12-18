#pragma once

#include <memory>

class BattleScene;
class GameStartScene;
class GameEndScene;
class LoadingScene;
class MenuScene;

class SceneManager
{
private:
	std::unique_ptr<BattleScene> _battleScene;
	std::unique_ptr<GameStartScene> _gameStartScene;
	std::unique_ptr<GameEndScene> _gameEndScene;
	std::unique_ptr<LoadingScene> _loadingScene;
	std::unique_ptr<MenuScene> _menuScene;

	bool _isBattleSceneActive = false;
	bool _isGameStartSceneActive = false;
	bool _isGameEndSceneActive = false;
	bool _isLoadingSceneActive = false;
	bool _isMenuSceneActive = false;

	bool* GetActiveSceneFlag();
	void SwitchScene(bool& nextSceneFlag);

public:
	SceneManager();
	~SceneManager();

	void Init(); 
	void CreateAgainScenes();

	void MoveToBattleScene();
	void MoveToGameStartScene();
	void MoveToGameEndScene();
	void MoveToLoadingScene();
	void MoveToMenuScene();

	void ReleaseScenes();
	void ResetScenes();
	void Terminate();

	bool IsBattleSceneActive() const { return _isBattleSceneActive; }
	bool IsGameStartSceneActive() const { return _isGameStartSceneActive; }
	bool IsGameEndSceneActive() const { return _isGameEndSceneActive; }
	bool IsLoadingSceneActive() const { return _isLoadingSceneActive; }
	bool IsMenuSceneActive() const { return _isMenuSceneActive; }

	BattleScene* GetBattleScene() { return _battleScene.get(); }
	GameStartScene* GetGameStartScene() { return _gameStartScene.get(); }
	GameEndScene* GetGameEndScene() { return _gameEndScene.get(); }
	LoadingScene* GetLoadingScene() { return _loadingScene.get(); }
	MenuScene* GetMenuScene() { return _menuScene.get(); }
	
	

};

extern SceneManager* g_sceneManager; //ÉOÉçÅ[ÉoÉãïœêî

