#pragma once
#include "CHUD.h"

class CPokemon;

class CSkill_Select :
    public CHUD
{
private:
    CPokemon* m_pMyPokemon;
    CPokemon* m_pEnemyPokemon;



public:
    virtual void render(HDC _dc) override;
    virtual void tick() override;

public:
    void FindSkill();
    
    

public:
    CSkill_Select();
    ~CSkill_Select();
};



