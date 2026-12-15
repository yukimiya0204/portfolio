#include "OperatorUI.h"

#include "Application.h"
#include "Pipeline.h"
#include "OperationUI.h"

void OperatorUI::Init(SceneType type)
{
	switch (type)
	{
		case START_SCENE: {
			OperationUI* op1 = new OperationUI("gamescene_shift.png", 0); op1->Init(); 
			OperationUI* op2 = new OperationUI("gamescene_space.png", 1); op2->Init(); 
			_operations.push_back(op1);
			_operations.push_back(op2);
		break;
		}
		case BATTLE_SCENE: {
			OperationUI* op1 = new OperationUI("battlescene_Ekey.png", 0); op1->Init();
			OperationUI* op2 = new OperationUI("battlescene_Qkey.png", 1); op2->Init();
			OperationUI* op3 = new OperationUI("battlescene_ADkey.png", 2); op3->Init();
			_operations.push_back(op1);
			_operations.push_back(op2);
			_operations.push_back(op3);
			break;
		}
	}
   
}

void OperatorUI::Update() {
	for (auto& op : _operations) {
		op->Update();
	}
}

void OperatorUI::Draw() {
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetUiPSO().Get());
	for (auto& op : _operations) {
		op->Draw();
	}
	g_app->GetCmdList()->SetPipelineState(g_app->GetPipeline()->GetNormalPSO().Get());
}

void OperatorUI::Terminate() {
	for (auto& op : _operations) {
		op->Terminate();
	}
	_operations.clear();
}

