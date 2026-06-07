#pragma once
#include "CPokemon.h"
class CSlaking :
    public CPokemon
{
public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE(CSlaking);

public:
    CSlaking();
    ~CSlaking();
};

 

