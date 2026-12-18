#pragma once
#include "struct.h"

class Magic
{
private:
    MagicData _data;
	Status* _status;

public:
    Magic();
    ~Magic();

    void Init(MagicData& data, Status* status);
    void Update(Status& enemyStatus);

    Clip& GetClip() { return _data.clip; }
};

