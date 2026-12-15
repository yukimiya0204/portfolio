#include "Magic.h"

Magic::Magic() {
}

Magic::~Magic() {
}

void Magic::Init(MagicData& data) {
    _data = data;
}

void Magic::Update(Status& enemyStatus, Status& playerStatus) {
    enemyStatus.hp -= _data.dmg;
    playerStatus.ep -= _data.epCost;

}
