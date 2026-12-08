#pragma once

#include "../Scene.h"

class SettingsScene : public Scene
{
public:
    SettingsScene();
    ~SettingsScene() override;

    void Init() override;
    void Update() override;
    void Draw() override;
    void Terminate() override;
};
