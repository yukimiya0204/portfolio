#include "GameStartScene.h"

#include "Application.h"
#include "Pipeline.h"
#include "Camera.h"
#include "Player.h"
#include "Enemy.h"
#include "Cube.h"
#include "Floor.h"
#include "Focus.h"

GameStartScene::GameStartScene()
	: Scene()
{
	Init();
}

GameStartScene::~GameStartScene() {

}

void GameStartScene::Init() {
   _player = std::make_unique<Player>(FileMap::PLAYER);
	_enemy = std::make_unique<Enemy>(FileMap::ENEMY);
	_camera = std::make_unique<Camera>();
	_actorCube = std::make_unique<Cube>();
	_actorFloor = std::make_unique<Floor>();
	_focus = std::make_unique<Focus>(*_player, *_camera);

	g_app->SetEnemy(_enemy.get());

	g_app->SetActor(_actorCube.get());
	g_app->SetActor(_actorFloor.get());

	//Ž‹“_À•W‚ÌÝ’è
   _camera->Follow(*_player);
}

void GameStartScene::Update() {
	_camera->Update();	
	_player->Update(_camera->GetYaw());
	_enemy->Update(_camera->GetYaw());

	_camera->Follow(*_player);
	_focus->Update();
	_actorCube->Update();
	_actorFloor->Update();
}

void GameStartScene::Draw() {
	// •`‰æˆ—‚Í‚¶‚ß
	g_app->runBegin(XMFLOAT4{ 1.0f, 1.0f, 0.0f, 0.5f });
	//•`‰æ€”õ [ƒpƒCƒvƒ‰ƒCƒ“‚ÌÝ’è]
	g_app->GetPipeline()->Run();
	g_app->GetCmdList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//•`‰æˆ—‚Ì‘O‚És‚¤ˆ—
	_camera->Bind();
	

	//•`‰æˆ—
	_actorCube->Draw();
	_actorFloor->Draw();

	_player->Draw();
	_enemy->Draw();
	_focus->Draw();

	//ŽŸ‚Ì•`‰æ€”õ
	g_app->runEnd();

}
void GameStartScene::Terminate() {

}

