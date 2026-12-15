#include "GameStartScene.h"

#include "Application.h"
#include "Pipeline.h"
#include "Camera.h"
#include "Player.h"
#include "BattlePlayer.h"
#include "Enemy.h"
#include "Floor.h"
#include "Focus.h"

#include "OperatorUI.h"
#include "struct.h"

GameStartScene::GameStartScene()
	: Scene()
{
}

GameStartScene::~GameStartScene() {

}

void GameStartScene::Init() {
  Terminate();

	_player = std::make_unique<Player>(FileMap::PLAYER, _cpuData.player);
	_player->Init(FileMap::PLAYER, _cpuData.player);
	_enemy = std::make_unique<Enemy>(FileMap::ENEMY, _cpuData.enemy);
	_enemy->Init(FileMap::ENEMY, _cpuData.enemy);
	_camera = std::make_unique<Camera>();
	_actorFloor = std::make_unique<Floor>();
	_actorFloor->Init();
   _focus = std::make_unique<Focus>(*_player, *_camera);
	_focus->Init();

    g_app->SetEnemy(_enemy.get());
	g_app->SetPlayer(_player.get());

	g_app->SetActor(_actorFloor.get());

	//Ž‹“_À•W‚ÌÝ’è
   _camera->Follow(*_player);

   _operatorUI = std::make_unique<OperatorUI>();
   _operatorUI->Init(START_SCENE);	
}

void GameStartScene::Update() {
	_camera->Update();	
	_player->Update(_camera->GetYaw());
	_enemy->Update(_camera->GetYaw());

	_camera->Follow(*_player);
	_focus->Update();
	_actorFloor->Update();
	_operatorUI->Update();
}

void GameStartScene::Draw() {
	// •`‰æˆ—‚Í‚¶‚ß
	g_app->runBegin(XMFLOAT4{ 1.0f, 1.0f, 0.0f, 1.0f });
	//•`‰æ€”õ [ƒpƒCƒvƒ‰ƒCƒ“‚ÌÝ’è]
	g_app->GetPipeline()->Run();
	g_app->GetCmdList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//•`‰æˆ—‚Ì‘O‚És‚¤ˆ—
	_camera->Draw();

	//•`‰æˆ—
	_actorFloor->Draw();

	_enemy->Draw();
	_focus->Draw();
	_player->Draw();

	const float screenSize[] = {
	static_cast<float>(g_app->GetWindowWidth()),
	static_cast<float>(g_app->GetWindowHeight())
	};
	g_app->GetCmdList()->SetGraphicsRoot32BitConstants(0, 2, screenSize, 0);
	
	//ui
	_operatorUI->Draw();
	//ŽŸ‚Ì•`‰æ€”õ
	g_app->runEnd();

}
void GameStartScene::Terminate() {
	g_app->WaitGpu();
	
	_player.reset();
	_enemy.reset();
	_camera.reset();
	_actorFloor.reset();
	_focus.reset();
	_operatorUI.reset();

	_BattlePlayer = nullptr;
}

