#pragma once
#include "struct.h"

class Magic
{
private:
    MagicData _data;

public:
    Magic();
    ~Magic();

    void Init(MagicData& data);
    void Update(Status& enemyStatus, Status& playerStatus);

    Clip& GetClip() { return _data.clip; }
};

