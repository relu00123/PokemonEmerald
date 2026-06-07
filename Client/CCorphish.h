#pragma once
#include "CPokemon.h"
class CCorphish :
    public CPokemon
{
public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE(CCorphish);

public:
    CCorphish();
    ~CCorphish();
};
 