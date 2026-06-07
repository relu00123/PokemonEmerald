#pragma once
#include "CPokemon.h"
class CZangoose :
    public CPokemon
{
public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE(CZangoose);

public:
    CZangoose();
    ~CZangoose();
};

 
