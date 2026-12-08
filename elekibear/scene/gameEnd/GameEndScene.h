#pragma once

#include "../Scene.h"

class GameEndScene : public Scene
{
public:
    GameEndScene();
    ~GameEndScene() override;

    void Init() override;
    void Update() override;
    void Draw() override;
    void Terminate() override;
};
