#pragma once

#include "Scene.h"
#include "struct.h"


#include <memory>

class Floor;
class BattlePlayer;
class Player;
class BattleEnemy;
class BattleCamera;
class BattleFocus;
class PlayerStatusUI;
class EnemyStatusUI;
class OperatorUI;
class TurnManager;

class BattleScene : public Scene
{
private: 
	bool isSceneFinished = false;
	bool won = false;

	bool isTurnFinished = false;
	bool willTurn = true;
	bool isTurning = false;
	std::unique_ptr<TurnManager> _turnManager;
    //actors 
	std::unique_ptr<Floor> _actorFloor;
  
    //player
	Turn* _currentTurnPtr = nullptr;
	BattlePlayer* _currentTurnPlayer = nullptr;
	std::vector<std::unique_ptr<BattlePlayer>> _battlePlayers;
    //enemy
	BattleEnemy* _currentTurnEnemy = nullptr;
    std::vector<std::unique_ptr<BattleEnemy>> _enemies;
    //camera
	std::unique_ptr<BattleCamera> _camera;

    //focus
	std::unique_ptr<BattleFocus> _focus;

    //load data
	BattleCpuData _cpuData;

    //ui data
	std::vector <std::unique_ptr<PlayerStatusUI>> _playerStatusUI;
	std::vector <std::unique_ptr<EnemyStatusUI>> _enemyStatusUI;
	std::unique_ptr<OperatorUI> _operatorUI;

	void SetupEnemyUIInfo();
public:
    BattleScene();
    ~BattleScene() override;

    void Init() override;
    void Update() override;
    void Draw() override;
    void Terminate() override;

	void RemoveEnemy(int index);
	bool GetIsAlivePlayer();
	BattlePlayer* GetAlivePlayer();

	void SetIsSceneFinished(bool value) { isSceneFinished = value; }
	bool GetIsSceneFinished() const { return isSceneFinished; }
	void DidWin(bool value) { won = value; }
	bool GetDidWin() const { return won; }

	void SetCpuData(BattleCpuData data) { _cpuData = data; }
	void SetIsTurning(bool value) { willTurn = value; }
	void SetTurnFinished() { isTurnFinished = true; }
	void SetNotTurnFinished() { isTurnFinished = false; }
	bool GetIsTurnFinished() const { return isTurnFinished; }
    std::vector<BattlePlayer*> GetPlayers() const;
	std::vector<BattleEnemy*> GetEnemies() const;
	BattleCamera* GetCamera() const { return _camera.get(); }
    TurnManager* GetTurnManager() const { return _turnManager.get(); }
};
