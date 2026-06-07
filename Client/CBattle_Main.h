#pragma once
#include "CHUD.h"

enum class Battle_Main_State
{
    WHAT_TO_DO,
    NONE,
};


class CBattle_Main :
    public CHUD
{

public:
    virtual void render(HDC _dc) override;
    virtual void tick() override;


public:
    void RunAway();
    virtual void ToCharInventory(); // CHUD에도 똑같은 함수가 있다..
    virtual void ToPokemonInventory();
    void ToFightHUD();
    
public:
    CBattle_Main();
    ~CBattle_Main();
};

 
