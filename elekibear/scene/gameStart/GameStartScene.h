#pragma once

#include "../Scene.h"

#include <string>
#include <memory>
#include <DirectXMath.h>

class Player;
class BattlePlayer;
class Enemy;
class Camera;
class Floor;
class Focus;
class OperatorUI;

class GameStartScene : public Scene
{
private:
    //•¨‘Ì
    std::unique_ptr<Player> _player;
    BattlePlayer* _BattlePlayer;
    std::unique_ptr<Enemy> _enemy;
    std::unique_ptr<Camera> _camera;
    std::unique_ptr<Floor> _actorFloor;
	std::unique_ptr<Focus> _focus;
    GameStartCpuData _cpuData;
	std::unique_ptr<OperatorUI> _operatorUI;

public:
    GameStartScene();
    ~GameStartScene() override;

    void Init() override;
    void Update() override;
    void Draw() override;
    void Terminate() override;

    Camera* GetCamera() { return _camera.get(); }
    Player* GetPlayer() { return _player.get(); }
    void SetCpuData(GameStartCpuData data) { _cpuData = data; }
};
