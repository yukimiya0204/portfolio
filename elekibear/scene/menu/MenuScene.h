#pragma once

#include "../Scene.h"

#include <memory>



// @class ˆê”ÔÅ‰‚É•\¦‚³‚ê‚éƒV[ƒ“
// @brief •ªŠòæ‚ÍSettingsScene‚©GameStartScene GameEndScene‚©
// 

class Menu;

class MenuScene : public Scene
{
private:
    std::unique_ptr<Menu> _menu;
public:
    MenuScene();
    ~MenuScene() override;
  
    void Init() override;
    void Update() override;
    void Draw() override;
    void Terminate() override;
	Menu& GetMenu() { return *_menu; }

	void SetMousePos(XMFLOAT2 mousePos);
};
