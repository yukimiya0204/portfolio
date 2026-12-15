#include "MenuScene.h"

#include "Application.h"
#include "Pipeline.h"
#include "Menu.h"

MenuScene::MenuScene()
	: Scene()
{
}

MenuScene::~MenuScene() {};

void MenuScene::Init() {
   _menu = std::make_unique<Menu>();
	_menu->Init();

}
void MenuScene::Update() {
    if (!_menu) return;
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
  if (!_menu) {
		g_app->runEnd();
		return;
	}
	_menu->Draw();

	//ŽŸ‚Ì•`‰æ€”õ
	g_app->runEnd();
}
void MenuScene::Terminate() {
	_menu.reset();
}


void MenuScene::SetMousePos(XMFLOAT2 mousePos) {
   if (!_menu) return;
	_menu->SetMousePos(mousePos);
}
