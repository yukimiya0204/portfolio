#pragma once

#include "struct.h"

class Skill
{
private:
	SkillData _data;
	Status* _status;
public: 
	Skill();
	~Skill();

	void Init(SkillData& data, Status* status);
	void Update(Status& status);

	Clip& GetClip() { return _data.clip; }
};