#pragma once

#include "FBXModel.h"

class Player;

class Enemy : public FBXModel
{
private:
	static HRESULT result;

    FileMap::Enemy _characterId;
	
    int index = 0;
	float _verticalSpeed = 0.0f;
	float _yaw = 0.0f;

	bool isTargeting = false;

	Clip _clipCombative;


	//ä÷êî
   void Init_LoadModel(AssimpLoader& loader, FileMap::Enemy& character);
	void Init_BonePallete();

	void Update_CombativeAnim(float deltaTime);
	float Update_DeltatimeCalc();
	void Update_StandAnim(float deltaTime);
	void Update_Gravity(float deltaTime);

	void Draw_Model();

public:
  Enemy(FileMap::Enemy character, EnemyCpuData cpuData);
	~Enemy();
  void Init(FileMap::Enemy character, EnemyCpuData cpuData);
	void Update(float cameraYaw) override;
	void Draw() override;

	void SetTargeting(bool targeting) { isTargeting = targeting; }
	void SetIndex(int idx) { index = idx; }
	int GetIndex() const { return index; }
	FileMap::Enemy GetCharacterId() const { return _characterId; }
};