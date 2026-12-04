#pragma once

#include <Windows.h>
#include <DirectXMath.h>

#include "../common/struct.h"

using namespace DirectX;

class Application;

class Scene
{
protected:
public:
    Scene();
    virtual ~Scene();

    virtual void Init();
    virtual void Update();
    virtual void Draw();
    virtual void Terminate();
};
