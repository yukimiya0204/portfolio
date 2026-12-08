#pragma once

#include "../Scene.h"

class LoadingScene : public Scene
{
public:
    LoadingScene();
    ~LoadingScene() override;

    void Init() override;
    void Update() override;
    void Draw() override;
    void Terminate() override;
};
