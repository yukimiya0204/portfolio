#pragma once

#include "../Scene.h"

class BattleScene : public Scene
{
public:
    BattleScene();
    ~BattleScene() override;

    void Init() override;
    void Update() override;
    void Draw() override;
    void Terminate() override;
};
