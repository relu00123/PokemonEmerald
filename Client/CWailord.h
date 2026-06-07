#pragma once
#include "CPokemon.h"
class CWailord :
    public CPokemon
{
public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE(CWailord);

public:
    CWailord();
    ~CWailord();
};


 
