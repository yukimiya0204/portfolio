#pragma once

#include "../Scene.h"

#include <string>
#include <memory>
#include <DirectXMath.h>

class Player;
class Enemy;
class Camera;
class Floor;
class Cube;
class Focus;

class GameStartScene : public Scene
{
private:
    //•¨‘Ì
	std::unique_ptr<Player> _player;
	std::unique_ptr<Enemy> _enemy;
    std::unique_ptr<Camera> _camera;
    std::unique_ptr<Floor> _actorFloor;
    std::unique_ptr<Cube> _actorCube;
	std::unique_ptr<Focus> _focus;

public:
    GameStartScene();
    ~GameStartScene() override;

    void Init() override;
    void Update() override;
    void Draw() override;
    void Terminate() override;

    Camera* GetCamera() { return _camera.get(); }
};
