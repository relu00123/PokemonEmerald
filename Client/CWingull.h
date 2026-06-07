#pragma once
#include "CPokemon.h"
class CWingull :
    public CPokemon
{

public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE(CWingull);

public:
    CWingull();
    ~CWingull();
};

