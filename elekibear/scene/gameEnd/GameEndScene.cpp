#include "GameEndScene.h"

#include "Application.h"
#include "Pipeline.h"
#include "GameEnd.h"

GameEndScene::GameEndScene()
	: Scene()
{
}

GameEndScene::~GameEndScene() {};

void GameEndScene::GameEndInit(bool isClear) {
 Terminate();

	_gameEnd = std::make_unique<GameEnd>();
	_gameEnd->Init(isClear);
}
void GameEndScene::Update() {
 if (!_gameEnd) return;
	_gameEnd->Update();
}
void GameEndScene::Draw() {
	if (!_gameEnd) return;

	// •`‰æˆ—‚Í‚¶‚ß
	g_app->runBegin(XMFLOAT4{ 0.0f, 0.0f, 0.0f, 1.0f });
	//•`‰æ€”õ [ƒpƒCƒvƒ‰ƒCƒ“‚ÌÝ’è]
	g_app->GetCmdList()->SetGraphicsRootSignature(g_app->GetPipeline()->GetRootSignature().Get());
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetUiPSO().Get());
	const float screenSize[] = {
		  static_cast<float>(g_app->GetWindowWidth()),
		  static_cast<float>(g_app->GetWindowHeight())
	};
	g_app->GetCmdList()->SetGraphicsRoot32BitConstants(0, 2, screenSize, 0);

	g_app->GetCmdList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	//•`‰æ
	_gameEnd->Draw();

	//ŽŸ‚Ì•`‰æ€”õ
	g_app->runEnd();
}
void GameEndScene::Terminate() {
	_gameEnd.reset();
}


void GameEndScene::SetMousePos(XMFLOAT2 mousePos) {
    if (!_gameEnd) return;
	_gameEnd->SetMousePos(mousePos);
}
