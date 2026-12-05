#pragma once

#include "../Scene.h"

#include <string>
#include <memory>
#include <DirectXMath.h>

class PMDModel;
class FBXModel;
class Camera;
class Cylinder;
class Floor;
class Cube;

class GameStartScene : public Scene
{
private:
    bool _useCylinderPlayer;

    //•¨‘Ì
    std::unique_ptr<PMDModel> _model;
	std::unique_ptr<FBXModel> _fbxModel;
    std::unique_ptr<Cylinder> _cylinder;
    std::unique_ptr<Camera> _camera;
    std::unique_ptr<Floor> _actorFloor;
    std::unique_ptr<Cube> _actorCube;

public:
    GameStartScene(bool useCylinderPlayer);
    ~GameStartScene() override;

    void Init() override;
    void Update() override;
    void Draw() override;
    void Terminate() override;

    Camera* GetCamera() { return _camera.get(); }
};
