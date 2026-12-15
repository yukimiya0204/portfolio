#include "EnemyStatusUI.h"

#include "Application.h"
#include "Pipeline.h"
#include "BackGroundUI.h"
#include "AvatorUI.h"
#include "EnemyBarUI.h"

EnemyStatusUI::EnemyStatusUI(EnemyBarUIInfo enemyStatusUIInfo, Status* status, SceneData* sceneData)
	: _info(enemyStatusUIInfo), _status(status), _sceneData(sceneData) {
}

EnemyStatusUI::~EnemyStatusUI() {
}

void EnemyStatusUI::Init() {
	_hpBarUI = std::make_unique<EnemyBarUI>(_info, &_status->hp, &_status->maxHp, _sceneData);
	_hpBarUI->Init();
}

void EnemyStatusUI::Update() {
	_hpBarUI->Update();
}

void EnemyStatusUI::Draw() {
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetColor2DPSO().Get());
	_hpBarUI->Draw();
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}

void EnemyStatusUI::Terminate() {
	_hpBarUI->Terminate();
}