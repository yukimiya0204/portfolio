#include "GameStartScene.h"

#include "../../Application.h"
#include "../../Pipeline.h"
#include "../../Camera.h"
#include "../../Cylinder.h"
#include "../../fbx/FBXModel.h"
#include "../../pmd/Model.h"
#include "../../Cube.h"
#include "../../Floor.h"

GameStartScene::GameStartScene(bool useCylinderPlayer)
	: Scene(), _useCylinderPlayer(useCylinderPlayer)
{
	Init();
}

GameStartScene::~GameStartScene() = default;

void GameStartScene::Init() {
	if (_useCylinderPlayer) {
       _cylinder = std::make_unique<Cylinder>();
	}
	else {
		_fbxModel = std::make_unique<FBXModel>();
		//_model = std::make_unique<Model>();
	}
	_camera = std::make_unique<Camera>();
	_actorCube = std::make_unique<Cube>();
	_actorFloor = std::make_unique<Floor>();

	//Ž‹“_À•W‚ÌÝ’è
	if (_useCylinderPlayer) {
		_camera->Follow(*_cylinder);
	}
	else {
		_camera->Follow(*_fbxModel);
		//_camera->Follow(*_model);
	}
}

void GameStartScene::Update() {
	_camera->UpdateRotation();
	if (_useCylinderPlayer) {
		_cylinder->Update(_camera->GetYaw());
		_camera->Follow(*_cylinder);
	}
	else {
		_fbxModel->Update(_camera->GetYaw());
		_camera->Follow(*_fbxModel);
		//_model->Update(_camera->GetYaw());
		//_camera->Follow(*_model);
	}
	_actorCube->Update();
	_actorFloor->Update();
}

void GameStartScene::Draw() {
	// •`‰æˆ—‚Í‚¶‚ß
	g_app->runBegin(XMFLOAT4{ 1.0f, 1.0f, 0.0f, 1.0f });
	//•`‰æ€”õ [ƒpƒCƒvƒ‰ƒCƒ“‚ÌÝ’è]
	g_app->GetPipeline()->Run();
	g_app->GetCmdList()->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	//•`‰æˆ—‚Ì‘O‚És‚¤ˆ—
	_camera->Bind();

	//•`‰æˆ—
	_actorCube->Draw();
	_actorFloor->Draw();

	if (_useCylinderPlayer) {
		_cylinder->Draw(); 
	}
	else {
		_fbxModel->Draw();
		//_model->Draw();
	}

	//ŽŸ‚Ì•`‰æ€”õ
	g_app->runEnd();

}
void GameStartScene::Terminate() {

}

