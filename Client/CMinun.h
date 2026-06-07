#pragma once
#include "CPokemon.h"
class CMinun :
    public CPokemon
{
public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE(CMinun);

public:
    CMinun();
    ~CMinun();
};
 


