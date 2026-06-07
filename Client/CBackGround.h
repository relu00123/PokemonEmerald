#pragma once
#include "CObj.h"

class CTexture;

enum class BACKGROUND_LAYER
{
    FIRST,
    SECOND,
};

enum class BACKGROUND_ATTRIBUTE
{
    MOVE_UP,
    MOVE_DOWN,
    MOVE_LEFT,
    MOVE_RIGHT,
    GRASS_MOVE,
    NONE,
};

class CBackGround :
    public CObj
{
private:
    BACKGROUND_LAYER m_eLayerType;
    BACKGROUND_ATTRIBUTE m_eAttribute;

    CTexture* m_pTexture;
    float     m_fTimer;
    float     m_fMaxTime;
    bool      m_bTimerUse;

    Vec2      m_vStartPos;
    Vec2      m_vEndPos;
    float     m_fspeed;
    float     m_fAccTime;

public:
    CTexture* GetTexture() { return m_pTexture; }
    void      SetTexture(CTexture* _pTexture) { m_pTexture = _pTexture; }
    void      SetAttribute(BACKGROUND_ATTRIBUTE _Attribute) { m_eAttribute = _Attribute; }


    void      SetEndPos(Vec2 _EndPos) { m_vEndPos = _EndPos; }
    void      SetSpeed(float _fSpeed) { m_fspeed = _fSpeed; }

   
    
    
public:
    virtual void tick();
    virtual void render(HDC _dc);

public:
    void SetMaxTime(float _fMaxTime) { m_fMaxTime = _fMaxTime; }
    void TimerUse(float _fMaxTime) { m_bTimerUse = true; m_fMaxTime = _fMaxTime; }

    CLONE_DEACTIVATE(CBackGround);

public:
    CBackGround();
    ~CBackGround();
};

