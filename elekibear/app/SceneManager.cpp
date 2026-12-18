#include "SceneManager.h"

#include "Application.h"
#include "CollisionManager.h"

#include "MenuScene.h"
#include "LoadingScene.h"
#include "GameStartScene.h"
#include "GameEndScene.h"
#include "BattleScene.h"

SceneManager* g_sceneManager = nullptr; 

SceneManager::SceneManager() {
}

SceneManager::~SceneManager() {
}

void SceneManager::Init() {
    _isBattleSceneActive = false;
    _isGameStartSceneActive = false;
    _isGameEndSceneActive = false;
    _isLoadingSceneActive = false;
    _isMenuSceneActive = false;


    _isMenuSceneActive = true;

    _menuScene = std::make_unique<MenuScene>();
    _menuScene->Init();
	CreateAgainScenes();
}

void SceneManager::CreateAgainScenes() {
    _loadingScene = std::make_unique<LoadingScene>();
    _gameStartScene = std::make_unique<GameStartScene>();
    _gameStartScene->Init();
    _battleScene = std::make_unique<BattleScene>();
    _gameEndScene = std::make_unique<GameEndScene>();
}

bool* SceneManager::GetActiveSceneFlag() {
    if (_isBattleSceneActive) return &_isBattleSceneActive;
    if (_isGameStartSceneActive) return &_isGameStartSceneActive;
    if (_isGameEndSceneActive) return &_isGameEndSceneActive;
    if (_isLoadingSceneActive) return &_isLoadingSceneActive;
    if (_isMenuSceneActive) return &_isMenuSceneActive;
    return nullptr;
}

void SceneManager::SwitchScene(bool& nextSceneFlag) {
    if (bool* activeSceneFlag = GetActiveSceneFlag()) {
        *activeSceneFlag = false;
    }
    nextSceneFlag = true;
}

void SceneManager::MoveToMenuScene() {
    SwitchScene(_isMenuSceneActive);
}

void SceneManager::MoveToGameStartScene() {
    SwitchScene(_isGameStartSceneActive);
}

void SceneManager::MoveToBattleScene() {
    SwitchScene(_isBattleSceneActive);
}


void SceneManager::MoveToGameEndScene() {
    SwitchScene(_isGameEndSceneActive);
}

void SceneManager::MoveToLoadingScene() {
    SwitchScene(_isLoadingSceneActive);
}

void SceneManager::ReleaseScenes() {
	g_app->WaitGPU();

	g_collisionManager->Clear_vector();
	g_app->ClearActors();
	g_app->ClearEnemies();
	g_app->ClearPlayer();

    _gameEndScene.reset();
	_battleScene.reset();
	_gameStartScene.reset();
	_loadingScene.reset();
}

void SceneManager::Terminate() {
	ReleaseScenes();
	_menuScene.reset();
}

void SceneManager::ResetScenes() {
    ReleaseScenes();
    CreateAgainScenes();
}