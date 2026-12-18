#include "Magic.h"

Magic::Magic() {
}

Magic::~Magic() {
}

void Magic::Init(MagicData& data, Status* status) {
    _data = data;
	_status = status;	
}

void Magic::Update(Status& enemyStatus) {
    enemyStatus.hp -= _data.dmg;
	_status->ep -= _data.epCost;

}
