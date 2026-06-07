#pragma once
#include "CLevel.h"


class CTexture;

class CIntro :
    public CLevel
{
private:
    int m_iIndex;
    int m_iMaxIndex;
    CTexture* m_pTextures[3];


public:
    void PlusIndex();
    void MinusIndex();



public:
    virtual void init() override;
    virtual void render(HDC _dc) override;
    virtual void tick() override;

    virtual void Enter() override;
    virtual void Exit() override;

public:
    CIntro();
    ~CIntro();
};


 

