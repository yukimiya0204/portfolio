#pragma once

#include "../Scene.h"

#include <memory>


class GameEnd;

class GameEndScene : public Scene
{
private:
    std::unique_ptr<GameEnd> _gameEnd;
public:
    GameEndScene();
    ~GameEndScene() override;

    void GameEndInit(bool isClear);
    void Update() override;
    void Draw() override;
    void Terminate() override;
    GameEnd& GetGameEnd() { return *_gameEnd; }

    void SetMousePos(XMFLOAT2 mousePos);
};
