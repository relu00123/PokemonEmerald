#pragma once
#include "CPokemon.h"
class CIllumise :
    public CPokemon
{
public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE(CIllumise);

public:
    CIllumise();
    ~CIllumise();
    
};


 

