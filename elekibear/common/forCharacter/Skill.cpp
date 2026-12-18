#include "Skill.h"

Skill::Skill() {
}

Skill::~Skill() {
}

void Skill::Init(SkillData& data, Status* status) {
	_data = data;
	_status = status;
}

void Skill::Update(Status& status) {
	status.hp -= (_data.dmg + _status->atk); 
}
