#pragma once

#include "struct.h"
#include <vector>

class BattlePlayer;
class BattleEnemy;

class TurnManager {
private:


	size_t index;
	std::vector<Turn> turns;
	bool isVecChanged;

	void ResetTurn();
public:
	TurnManager();
	~TurnManager();
	void AddPlayer(BattlePlayer* player);
	void AddEnemy(BattleEnemy* enemy);
	void Update();
	void NextTurn();
	Turn* GetCurrentTurn();
	void RemoveTurn(void* turn);
};