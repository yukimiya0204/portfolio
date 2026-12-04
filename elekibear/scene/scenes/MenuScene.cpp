#include "MenuScene.h"

#include "../../Application.h"
#include "../../Pipeline.h"
#include "../../Menu.h"

MenuScene::MenuScene()
	: Scene()
{
	Init();
}

MenuScene::~MenuScene() {};

void MenuScene::Init() {
   _menu = std::make_unique<Menu>();

}
void MenuScene::Update() {
	_menu->Update();
}
void MenuScene::Draw() {
	
	// •`‰æˆ—‚Í‚¶‚ß
	g_app->runBegin(XMFLOAT4{0.0f, 0.0f, 0.0f, 1.0f});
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
	_menu->Draw();

	//ŽŸ‚Ì•`‰æ€”õ
	g_app->runEnd();
}
void MenuScene::Terminate() {}


void MenuScene::SetMousePos(XMFLOAT2 mousePos) {
	_menu->SetMousePos(mousePos);
}
