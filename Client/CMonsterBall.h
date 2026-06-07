#pragma once
#include "CItem.h"
class CMonsterBall :
    public CItem
{
public:
    CMonsterBall();
    ~CMonsterBall();

public:
    CLONE(CMonsterBall);
};

