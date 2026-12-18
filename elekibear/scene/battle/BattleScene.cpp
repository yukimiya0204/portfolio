#include "BattleScene.h"

#include "Application.h"
#include "SceneManager.h"
#include "GameStartScene.h"
#include "Pipeline.h"
#include "BattlePlayer.h"
#include "Player.h"
#include "BattleEnemy.h"
#include "Floor.h"
#include "BattleCamera.h"
#include "BattleFocus.h"

#include "PlayerStatusUI.h"
#include "EnemyStatusUI.h"
#include "OperatorUI.h"
#include "TurnManager.h"


BattleScene::BattleScene()
    : Scene()
{
}

BattleScene::~BattleScene()
{

}

void BattleScene::Init() {
	_turnManager = std::make_unique<TurnManager>();
	_actorFloor = std::make_unique<Floor>();
	_actorFloor->Init();

	for (int i = 0; i < static_cast<int>(_cpuData.enemies.size()); ++i) {
		auto& enemyData = _cpuData.enemies[i];
		auto enemy = std::make_unique<BattleEnemy>();
		enemy->Init(enemyData.id, enemyData, i);
		_turnManager->AddEnemy(enemy.get());
		_enemies.push_back(std::move(enemy));
	}

	for(int i = 0 ; i < static_cast<int>(_cpuData.players.size()); ++i) {
		auto& playerData = _cpuData.players[i];
      auto player = std::make_unique<BattlePlayer>();
		player->Init(playerData.id, playerData, i);
		_turnManager->AddPlayer(player.get());
		_battlePlayers.push_back(std::move(player));
	}
	
	_turnManager->Update();
	_currentTurnPtr = _turnManager->GetCurrentTurn();
	_currentTurnPlayer = static_cast<BattlePlayer*>(_currentTurnPtr->entity);

	_camera = std::make_unique<BattleCamera>();
	_camera->Init(*_currentTurnPlayer);
	_camera->UpdateForPlayer(*_currentTurnPlayer);
	
	_focus = std::make_unique<BattleFocus>(*_currentTurnPlayer, *_camera);
	_focus->Init();

	for (size_t i = 0; i < _battlePlayers.size(); ++i)
	{
		_playerStatusUI.push_back(std::make_unique<PlayerStatusUI>(i, &_battlePlayers[i]->GetStatus()));
		_playerStatusUI.back()->Init();
	}

    SetupEnemyUIInfo();
	_operatorUI = std::make_unique<OperatorUI>();
	_operatorUI->Init(BATTLE_SCENE);
}

void BattleScene::SetupEnemyUIInfo() {
	_enemyStatusUI.clear();
	
	const float windowWidth = static_cast<float>(g_app->GetWindowWidth());
	const float windowHeight = static_cast<float>(g_app->GetWindowHeight());
	const XMFLOAT2 hpBarSize = { windowWidth / 12.0f, windowHeight / 80.0f };
	constexpr float offsetY = 10.0f;

	SceneData* sceneData = _camera->GetSceneData();
	if (!sceneData) return;

	for (auto& enemy : _enemies) {
		EnemyBarUIInfo info{};
       info.position = &enemy->GetPosition();

		const XMFLOAT3 head = XMFLOAT3{ info.position->x, info.position->y + enemy->GetHeight(), info.position->z };
		const XMVECTOR s = XMVector3Project(
			XMLoadFloat3(&head),
			0.0f, 0.0f,
			windowWidth, windowHeight,
			0.0f, 1.0f,
			sceneData->proj, sceneData->view,
			XMMatrixIdentity());

		const float sx = XMVectorGetX(s);
		const float sy = XMVectorGetY(s);

		
		info.rect.left = sx - hpBarSize.x * 0.5f;
		info.rect.top = sy - offsetY - hpBarSize.y;
		info.rect.right = sx + hpBarSize.x * 0.5f;
		info.rect.bottom = sy - offsetY;
		info.color = { 0.8f, 0.2f, 0.1f, 1.0f };
		info.backGroundColor = { 0.25f, 0.25f, 0.25f, 1.0f };

		info.height = enemy->GetHeight();

		_enemyStatusUI.push_back(std::make_unique<EnemyStatusUI>(info, &enemy->GetStatus(), sceneData));
		_enemyStatusUI.back()->Init();
	}
}
	

void BattleScene::Update() {
	if (isTurnFinished)
	{
		_turnManager->NextTurn();
		_currentTurnPtr = _turnManager->GetCurrentTurn();
		willTurn = true;
		isTurnFinished = false;
	}
	const bool isPlayerTurn = _currentTurnPtr && _currentTurnPtr->isPlayer;
	const bool isEnemyTurn = _currentTurnPtr && !_currentTurnPtr->isPlayer;
	if (willTurn)
	{
		willTurn = false;
		isTurning = true;
		if (isPlayerTurn) {
			_currentTurnPlayer = static_cast<BattlePlayer*>(_currentTurnPtr->entity);
			_currentTurnPlayer->SetCanAct(true);
		}
		else if (isEnemyTurn) {
			_currentTurnEnemy = static_cast<BattleEnemy*>(_currentTurnPtr->entity);
			_currentTurnEnemy->SetCanAct(true);
			BattlePlayer* targetPlayer = nullptr;
			//ƒ‰ƒ“ƒ_ƒ€‘I‘ð
			while (targetPlayer == nullptr)
			{
				size_t randomIndex = RandomGen::getRandomInt(0, g_sceneManager->GetBattleScene()->GetPlayers().size() - 1);
				targetPlayer = g_sceneManager->GetBattleScene()->GetPlayers()[randomIndex];
			}
			_currentTurnEnemy->SetTargetPlayer(targetPlayer);
		}
	}

	_turnManager->Update();

	for(auto& player : _battlePlayers) {
		if(player->GetIsAlive()) player->Update();
	}
	for (auto& enemy : _enemies) {
		if(enemy->GetIsAlive()) enemy->Update(_camera->GetYaw());
	}
	_actorFloor->Update();

	
	if (isPlayerTurn)
	{
		_camera->UpdateForPlayer(*_currentTurnPlayer);
		_focus->Update(_currentTurnPlayer->GetTargetEnemyIndex());
	}
	if (isEnemyTurn)
	{
		_camera->UpdateForEnemy(*_currentTurnEnemy);
	}
	

	for(auto& statusUI : _playerStatusUI) {
		statusUI->Update();
	}	
	for (auto& enemyStatusUI : _enemyStatusUI) {
		enemyStatusUI->Update();
	}

	_operatorUI->Update();
	
}

void BattleScene::Draw() {
	g_app->runBegin(XMFLOAT4{ 1.0f, 0.0f, 1.0f, 1.0f });
	g_app->GetPipeline()->Run();
	g_app->GetCmdList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	const float screenSize[] = {
	   static_cast<float>(g_app->GetWindowWidth()),
	   static_cast<float>(g_app->GetWindowHeight())
	};
	const bool isEnemyTurn = _currentTurnPtr && !_currentTurnPtr->isPlayer;
	g_app->GetCmdList()->SetGraphicsRoot32BitConstants(0, 2, screenSize, 0);
	//camera
	_camera->Draw();
	//•`‰æ
	_actorFloor->Draw();
	
	for(auto& enemy : _enemies) {
		if(enemy->GetIsAlive()) enemy->Draw();
	}
	
	for (auto& player : _battlePlayers) {
		if (!player->GetIsAttacking() && !isEnemyTurn && 
			(player->GetId() == _currentTurnPlayer->GetId()) && (_camera->GetIsDefault()) )
		{
			_focus->Draw();
		}
		if(player->GetIsAlive()) player->Draw();
	}


	//UI•`‰æ
	if (_camera->GetIsDefault())
	{
		for (auto& statusUI : _playerStatusUI) {
			statusUI->Draw();
		}
		_operatorUI->Draw();
		if(!isEnemyTurn) {
			for (auto& enemyStatusUI : _enemyStatusUI) {
				enemyStatusUI->Draw();
			}
		}
	}
	
	//ŽŸ‚Ì•`‰æ€”õ
	g_app->runEnd();
}

void BattleScene::Terminate() {
	_currentTurnPtr = nullptr;
	_currentTurnPlayer = nullptr;
	_currentTurnEnemy = nullptr;

	_battlePlayers.clear();
	_enemies.clear();

	_playerStatusUI.clear();
	_enemyStatusUI.clear();
}

void BattleScene::RemoveEnemy(int index) {
	if (index < 0 || index >= static_cast<int>(_enemies.size())) {
		return; 
	}
	_enemies.erase(_enemies.begin() + index);

	if (index < static_cast<int>(_enemyStatusUI.size())) {
		_enemyStatusUI.erase(_enemyStatusUI.begin() + index);
	}
}

bool BattleScene::GetIsAlivePlayer() {
	for (const auto& player : _battlePlayers) {
		if (player->GetIsAlive()) {
			return true;
		}
	}
	return false;
}

BattlePlayer* BattleScene::GetAlivePlayer() {
	for (const auto& player : _battlePlayers) {
		if (player->GetIsAlive()) {
			return player.get();
		}
	}
	return nullptr;
}



std::vector<BattlePlayer*> BattleScene::GetPlayers() const {
	std::vector<BattlePlayer*> players;
	players.reserve(_battlePlayers.size());
	for (const auto& player : _battlePlayers) {
		players.push_back(player.get());
	}
	return players;
}

std::vector<BattleEnemy*> BattleScene::GetEnemies() const {
	std::vector<BattleEnemy*> enemies;
	enemies.reserve(_enemies.size());
	for (const auto& enemy : _enemies) {
		enemies.push_back(enemy.get());
	}
	return enemies;
}

