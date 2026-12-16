#include "Skill.h"

Skill::Skill() {
}

Skill::~Skill() {
}

void Skill::Init(SkillData& data) {
	_data = data;
}

void Skill::Update(Status& status) {
	status.hp -= _data.dmg; // Apply damage to the status
}
