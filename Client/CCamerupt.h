#pragma once
#include "CPokemon.h"
class CCamerupt :
    public CPokemon
{
public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE(CCamerupt);

public:
    CCamerupt();
    ~CCamerupt();

};

 


