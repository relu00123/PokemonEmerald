#pragma once
#include "CPokemon.h"
class CTreecko :
    public CPokemon
{
public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE(CTreecko);

public:
    CTreecko();
    ~CTreecko();
};

 
