#include "PlayerStatusUI.h"

#include "Application.h"
#include "Pipeline.h"
#include "BackGroundUI.h"
#include "AvatorUI.h"
#include "BarUI.h"

PlayerStatusUI::PlayerStatusUI(int index, Status* status)
	: _index(index), _status(status) {
}

PlayerStatusUI::~PlayerStatusUI() {
}

void PlayerStatusUI::Init() {
	_backGroundUI = std::make_unique<BackGroundUI>(_index);
	_backGroundUI->Init();
	_avatorUI = std::make_unique<AvatorUI>(_index, _status->avatorUIFileName, _backGroundUI.get());
	_avatorUI->Init();
	_hpBarUI = std::make_unique<BarUI>(_index, &_status->hp, &_status->maxHp, true, _backGroundUI.get());
	_hpBarUI->Init();
	_epBarUI = std::make_unique<BarUI>(_index, &_status->ep, &_status->maxEp, false, _backGroundUI.get());
	_epBarUI->Init();
}

void PlayerStatusUI::Update() {
	_backGroundUI->Update();
	_avatorUI->Update();
	_hpBarUI->Update();
	_epBarUI->Update();
}

void PlayerStatusUI::Draw() {
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetColor2DPSO().Get());
	_backGroundUI->Draw();
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetUiPSO().Get());
	_avatorUI->Draw();
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetColor2DPSO().Get());
	_hpBarUI->Draw();
	_epBarUI->Draw();
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}

void PlayerStatusUI::Terminate() {
	_backGroundUI->Terminate();
	_avatorUI->Terminate();
	_hpBarUI->Terminate();
  _epBarUI->Terminate();
}