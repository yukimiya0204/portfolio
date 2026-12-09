#pragma once

#include "FBXModel.h"

class Enemy : public FBXModel
{
private:
	static HRESULT result;
	float _verticalSpeed = 0.0f;
	float _yaw = 0.0f;

	bool isCombative;

	//ä÷êî
	void Init_LoadModel(AssimpLoader& loader, FileMap::Character& character);
	void Init_LoadModelAnim(AssimpLoader& loader);
	void Init_BonePallete();

	void Update_InitFlag();
	float Update_DeltatimeCalc();
	void Update_CombativeAnim(float deltaTime);
	void Update_StandAnim(float deltaTime);
	void Update_Gravity(float deltaTime);

	void Draw_Model();

public:
	Enemy(FileMap::Character character);
	~Enemy();
	void Init(FileMap::Character character) override;
	void Update(float cameraYaw) override;
	void Draw() override;
};