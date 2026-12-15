#pragma once

#include "../Scene.h"
#include "common/struct.h"

#include <memory>


using namespace DirectX;

class Botton;

class GameEnd
{
private:

    BottonInfo _retryInfo;
    BottonInfo _exitInfo;
    BottonInfo _titleInfo;

    float _blankSpace = 30.0f;

    std::unique_ptr<Botton> _retryBotton;
    std::unique_ptr<Botton> _exitBotton;
    std::unique_ptr<Botton> _titleImage;
    XMFLOAT2 mousePos; // マウスの座標

	void LayoutButtons();
public:
    GameEnd();
    ~GameEnd();

    void Init(bool isClear);
    void Update();
    void Draw();

    Botton& GetRetryBotton() { return *_retryBotton; }
    Botton& GetExitBotton() { return *_exitBotton; }

    void SetMousePos(XMFLOAT2 mousePos);

};