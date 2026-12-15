#pragma once

#include "struct.h"

class Skill
{
private:
	SkillData _data;

public: 
	Skill();
	~Skill();

	void Init(SkillData& data);
	void Update(Status& status);

	Clip& GetClip() { return _data.clip; }
};