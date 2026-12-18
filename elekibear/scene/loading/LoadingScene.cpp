#include "LoadingScene.h"

#include "Application.h"
#include "Pipeline.h"
#include "SceneManager.h"
#include "BattleScene.h"
#include "GameStartScene.h"
#include "AssimpLoader.h"
#include "ResourceTable.h"

#include "CharacterLoader.h"

#include "Player.h"
#include "Enemy.h"	

#include "VertexBuffer.h"
#include "IndexBuffer.h"


LoadingScene::LoadingScene()
    : Scene()
{

}

LoadingScene::~LoadingScene() = default;

GameStartCpuData LoadingScene::LoadGameStartCpuData(std::atomic<float>& progress) {

	float total = _gameLoadSize;
	float done = 0.0f;
	auto step = [&]{progress = ++done / total;};

	AssimpLoader loader;
	GameStartCpuData out;
	//player
	loader.LoadModelData(PathMap::GetPath(FileMap::GetFileName(FileMap::NINJA)), out.player.modelData);				step();
	loader.LoadClipData(PathMap::GetPath("Ninja_Stand.fbx"), out.player.stand, out.player.modelData.skeleton);			step();
	loader.LoadClipData(PathMap::GetPath("Ninja_Walk.fbx"), out.player.walk, out.player.modelData.skeleton);			step();
	loader.LoadClipData(PathMap::GetPath("Ninja_Run.fbx"), out.player.run, out.player.modelData.skeleton);				step();
	loader.LoadClipData(PathMap::GetPath("Ninja_Punch.fbx"), out.player.punch, out.player.modelData.skeleton);			step();
	//enemy
	loader.LoadModelData(PathMap::GetPath(FileMap::GetFileName(FileMap::ENEMY)), out.enemy.modelData);					step();
	loader.LoadClipData(PathMap::GetPath("Enemy_Stand.fbx"), out.enemy.stand, out.enemy.modelData.skeleton);			step();
	loader.LoadClipData(PathMap::GetPath("Enemy_Combative.fbx"), out.enemy.combative, out.enemy.modelData.skeleton);	step();
	return out;
}

BattleCpuData LoadingScene::LoadBattleCpuData(std::atomic<float>& progress) {
	std::vector < FileMap::Player > playerParty = FileMap::GetRandomPlayerParty(FileMap::NINJA);
	std::vector < FileMap::Enemy > enemyParty = FileMap::GetRandomEnemyParty(FileMap::ENEMY);

	const float total = static_cast<float>(playerParty.size() * _playerBattleLoadSize) + 
						static_cast<float>(enemyParty.size() * _enemyBattleLoadSize);
	float done = 0.0f;
	auto step = [&]{progress = ++done / total;};

	
	BattleCpuData out;
	AssimpLoader loader;

	//player
	for (const auto& player : playerParty) {
		PlayerBattleCpuData playerOut;																					
		loader.LoadModelData(PathMap::GetPath(FileMap::GetFileName(player)), playerOut.modelData);						step();
		playerOut.id = player;																							step();
		std::string name = CharacterLoader::playerToString(player);													    step();
		playerOut.status = CharacterLoader::loadStatus(name);															step();
		playerOut.stand = CharacterLoader::loadAnimationData(playerOut.status.standFile, loader, playerOut.modelData);	step();
		playerOut.dead = CharacterLoader::loadAnimationData(playerOut.status.deadFile, loader, playerOut.modelData);	step();
		playerOut.emote = CharacterLoader::loadAnimationData(playerOut.status.emoteFile, loader, playerOut.modelData);	step();
		playerOut.skill = CharacterLoader::loadSkillData(playerOut.status.skillName, loader, playerOut.modelData);		step();
		playerOut.skill.clip = CharacterLoader::loadAnimationData(playerOut.skill.path, loader, playerOut.modelData);	step();
		playerOut.magic = CharacterLoader::loadMagicData(playerOut.status.magicName, loader, playerOut.modelData);		step();
		playerOut.magic.clip = CharacterLoader::loadAnimationData(playerOut.magic.path, loader, playerOut.modelData);	step();
		out.players.push_back(playerOut);
	}
	//enemy
	for (const auto& enemy : enemyParty) {
		EnemyBattleCpuData enemyOut;
		enemyOut.id = enemy;																							step();
		loader.LoadModelData(PathMap::GetPath(FileMap::GetFileName(enemy)), enemyOut.modelData);						step();
		std::string name = CharacterLoader::enemyToString(enemy);													    step();
		enemyOut.status = CharacterLoader::loadStatus(name);															step();
		enemyOut.stand = CharacterLoader::loadAnimationData(enemyOut.status.standFile, loader, enemyOut.modelData);		step();
		enemyOut.skill = CharacterLoader::loadSkillData(enemyOut.status.skillName, loader, enemyOut.modelData);			step();
		enemyOut.skill.clip = CharacterLoader::loadAnimationData(enemyOut.skill.path, loader, enemyOut.modelData);		step();

		out.enemies.push_back(enemyOut);
	}
	return out;
}

void LoadingScene::GameInit() {
	willBeBattle = false;
	willBeGameStart = true;
	_progress = 0.0f;

	_loadingStart = std::chrono::steady_clock::now();
	_gameFuture = std::async(std::launch::async, &LoadingScene::LoadGameStartCpuData, std::ref(_progress));

	UpdateBarSetting();
	BarVertex v[8] = {
       {{barX1, barY1, 0.0f}, {0.0f, 0.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX2, barY1, 0.0f}, {1.0f, 0.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX2, barY2, 0.0f}, {1.0f, 1.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX1, barY2, 0.0f}, {0.0f, 1.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX1, barY1, 0.0f}, {0.0f, 0.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barXp, barY1, 0.0f}, {1.0f, 0.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barXp, barY2, 0.0f}, {1.0f, 1.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barX1, barY2, 0.0f}, {0.0f, 1.0f}, {0.1f, 0.8f, 0.2f, 1.0f}}
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(v), sizeof(BarVertex), v, true);
	CreateIndexView();

}

void LoadingScene::BattleInit() {
	willBeBattle = true;
	willBeGameStart = false;
	_progress = 0.0f;
	_loadingStart = std::chrono::steady_clock::now();
	_battleFuture = std::async(std::launch::async, &LoadingScene::LoadBattleCpuData, std::ref(_progress));

	UpdateBarSetting();
	BarVertex v[8] = {
	   {{barX1, barY1, 0.0f}, {0.0f, 0.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX2, barY1, 0.0f}, {1.0f, 0.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX2, barY2, 0.0f}, {1.0f, 1.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX1, barY2, 0.0f}, {0.0f, 1.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX1, barY1, 0.0f}, {0.0f, 0.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barXp, barY1, 0.0f}, {1.0f, 0.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barXp, barY2, 0.0f}, {1.0f, 1.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barX1, barY2, 0.0f}, {0.0f, 1.0f}, {0.1f, 0.8f, 0.2f, 1.0f}}
	};

	_vertexBuffer = std::make_unique<VertexBuffer>(sizeof(v), sizeof(BarVertex), v, true);
	CreateIndexView();
}

void LoadingScene::UpdateBarSetting()
{
	const float W = g_app->GetWindowWidth();
	const float H = g_app->GetWindowHeight();

	barWidth = W * 0.6f;
	barHeight = 30.0f; // プログレスバーの幅と高さ
	barX1 = (W - barWidth) / 2.0f;
	barY1 = (H - barHeight) / 2.0f; // プログレスバーの位置
	barX2 = barX1 + barWidth;
	barY2 = barY1 + barHeight;
	barXp = barX1; // 初期値
}


void LoadingScene::Update() {
	UpdateBarSetting();
	BarVertex v[8] = {
	   {{barX1, barY1, 0.0f}, {0.0f, 0.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX2, barY1, 0.0f}, {1.0f, 0.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX2, barY2, 0.0f}, {1.0f, 1.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX1, barY2, 0.0f}, {0.0f, 1.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX1, barY1, 0.0f}, {0.0f, 0.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barXp, barY1, 0.0f}, {1.0f, 0.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barXp, barY2, 0.0f}, {1.0f, 1.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barX1, barY2, 0.0f}, {0.0f, 1.0f}, {0.1f, 0.8f, 0.2f, 1.0f}}
	};

	_vertexBuffer->UpdateBuffer(v, sizeof(v));

	using namespace std::chrono_literals;
	const float elapsed = std::chrono::duration<float>(std::chrono::steady_clock::now() - _loadingStart).count();
	const bool canLeaveLoading = elapsed >= _minLoadingSeconds;

	if(willBeBattle) 
	{
		if(!_battleFuture.valid()) return;
		if(_battleFuture.wait_for(0s) == std::future_status::ready && canLeaveLoading) 
		{
			BattleCpuData data = _battleFuture.get();
			g_sceneManager->GetBattleScene()->SetCpuData(data);
			g_sceneManager->GetBattleScene()->Init();
			g_sceneManager->MoveToBattleScene();
		}
	} 
	else if(willBeGameStart)
	{
		if(!_gameFuture.valid()) return;
		if(_gameFuture.wait_for(0s) == std::future_status::ready && canLeaveLoading) 
		{
			GameStartCpuData data = _gameFuture.get();
			g_sceneManager->GetGameStartScene()->SetCpuData(data);
			g_sceneManager->GetGameStartScene()->Init();
			g_sceneManager->MoveToGameStartScene();
		}
	}
	
}

void LoadingScene::Draw() {
	// 描画処理はじめ
	g_app->runBegin(XMFLOAT4{ 0.0f, 0.0f, 0.0f, 1.0f });
	//描画準備 [パイプラインの設定]
	g_app->GetCmdList()->SetGraphicsRootSignature(g_app->GetPipeline()->GetRootSignature().Get());
 g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetColor2DPSO().Get());
	g_app->GetCmdList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	const float screenSize[] = {
	   static_cast<float>(g_app->GetWindowWidth()),
	   static_cast<float>(g_app->GetWindowHeight())
	};
	g_app->GetCmdList()->SetGraphicsRoot32BitConstants(0, 2, screenSize, 0);
	//描画処理
	//更新アンド上書き込み
	DrawProgressBar(_progress);
	//view view
	g_app->GetCmdList()->IASetVertexBuffers(0, 1, &_vertexBuffer->GetVertexBufferView());
	g_app->GetCmdList()->IASetIndexBuffer(&_indexBuffer->GetIndexBufferView());
	//drawindex
	g_app->GetCmdList()->DrawIndexedInstanced(6, 1, 0, 0, 0);
	g_app->GetCmdList()->DrawIndexedInstanced(6, 1, 6, 0, 0);

	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
	//次の描画準備
	g_app->runEnd();
}

void LoadingScene::DrawProgressBar(float _progress) {

	barXp = barX1 + barWidth * _progress;
	
	BarVertex v[8] = {
       {{barX1, barY1, 0.0f}, {0.0f, 0.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX2, barY1, 0.0f}, {1.0f, 0.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX2, barY2, 0.0f}, {1.0f, 1.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},
		{{barX1, barY2, 0.0f}, {0.0f, 1.0f}, {0.25f, 0.25f, 0.25f, 1.0f}},

		{{barX1, barY1, 0.0f}, {0.0f, 0.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barXp, barY1, 0.0f}, {1.0f, 0.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barXp, barY2, 0.0f}, {1.0f, 1.0f}, {0.1f, 0.8f, 0.2f, 1.0f}},
		{{barX1, barY2, 0.0f}, {0.0f, 1.0f}, {0.1f, 0.8f, 0.2f, 1.0f}}
	};

	_vertexBuffer->UpdateBuffer(v, sizeof(v));
}	


void LoadingScene::CreateIndexView() {
	unsigned short barIndices[] = {
		0, 1, 2,
		0, 2, 3,
		4, 5, 6,
		4, 6, 7
	};
	_indexBuffer = std::make_unique<IndexBuffer>(sizeof(barIndices), barIndices, DXGI_FORMAT_R16_UINT);
}

void LoadingScene::Terminate() {
}
