#include "TurnManager.h"

#include "BattlePlayer.h"
#include "BattleEnemy.h"


TurnManager::TurnManager() : index(0) {
	isVecChanged = false;
}

TurnManager::~TurnManager() {}


void TurnManager::AddPlayer(BattlePlayer* player) {
	Turn turn;
	turn.isPlayer = true;
	turn.entity = player;
	turn.speed = player->GetStatus().spd;
	turns.push_back(turn);
	isVecChanged = true;
}

void TurnManager::AddEnemy(BattleEnemy* enemy) {
	Turn turn;
	turn.isPlayer = false;
	turn.entity = enemy;
	turn.speed = enemy->GetStatus().spd;
	turns.push_back(turn);
	isVecChanged = true;
}

void TurnManager::Update()
{
	if (isVecChanged) {
		std::sort(turns.begin(), turns.end(), [](const Turn& a, const Turn& b) {
			if(a.isPlayer != b.isPlayer) {
				return a.isPlayer; // ƒvƒŒƒCƒ„[‚ª—Dæ
			}
			return a.speed > b.speed;
		});
		isVecChanged = false;
	}

}

void TurnManager::NextTurn() {
	index++;
	if (index >= turns.size()) {
		ResetTurn();
	}
	
}

void TurnManager::ResetTurn() {
	index = 0;
}

Turn* TurnManager::GetCurrentTurn() {
	if (index < turns.size()) {
		return &turns[index];
	}
	return nullptr;
}

void TurnManager::RemoveTurn(void* turn) {
	auto it = std::find_if(turns.begin(), turns.end(), [turn](const Turn& t) {
		return t.entity == turn;
	});
	if (it != turns.end()) {
		turns.erase(it);
		isVecChanged = true;
	}
}




