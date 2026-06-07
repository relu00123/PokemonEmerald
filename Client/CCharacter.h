#pragma once
#include "CObj.h"

class CTexture;
class CProbe;
class CStartLevel;


enum class CurrentKey
{
    RIGHT,
    LEFT,
    DOWN,
    UP, 
    START,
    NONE
};

enum class PlayerDirection
{
    LEFT,
    RIGHT,
    UP,
    DOWN,
    NONE
};

enum class Battle_Texture
{
    IDLE,
    Throw_Ready,
    Throw_1,
    Throw_2,
    END,
};

enum class Battle_Move_Attribute
{
    LEFT,
    RIGHT,
    THROW,
    NONE,
};

class CCharacter :
    public CObj
{
private:
    float       m_fSpeed;   // 속력 ( scalar )
    CurrentKey  m_eCurrentKey;
    Vec2        m_vNextPos;
    Vec2        m_vPreviousPos;
    Vec2        m_vCurrentLook;
    Vec2        m_vPreviousLook;
    CProbe*     m_pProbe;
    int         m_iMoney;

    int         m_iBallX;
    int         m_iBallY;
    float       m_fBallFallSpeed;

    bool        m_bIsMoveable;
    bool        m_bIsCollisioned;
    bool        m_bPokemonSummoned;

    bool        m_bGrassStepped;
    bool        m_bDungeon;
    bool        m_bTown;

    PlayerDirection m_eDirection;

    CStartLevel* m_pStartLevel;


    // Grass 관련 변수
    CTexture* m_pOriginalGrassTex;
    Vec2      m_vOriginalGrassTexPos;



    // Battle 할때 필요한 내용들
private:
    Battle_Move_Attribute m_eBattleMoveAttribute;
    CTexture* m_pBattleTex[(UINT)Battle_Texture::END];
    Vec2      m_vBattleTexOffset[(UINT)Battle_Texture::END] = { Vec2(0.f, 0.f), Vec2(-20.f, -6.f), Vec2(0.f, 0.f), Vec2(0.f, 0.f) };
    int       m_iCurrentTexNum;
    float     m_fRenderSpeed;
    Vec2      m_vRenderEndPos;

    
public:
    virtual void tick() override;
    virtual void render(HDC _dc) override;

    virtual void BeginOverlap(CCollider* _pOther) override;
    virtual void OnOverlap(CCollider* _pOther) override;
    virtual void EndOverlap(CCollider* _pOther) override;

public:
    int     GetMoney() { return m_iMoney; }
    void    SetMoney(int _Money) { m_iMoney = _Money; }

public:
    void SetSpeed(float _f)  { m_fSpeed = _f;}
    Vec2 GetNextPos() { return m_vNextPos; }

public:
    CProbe* GetProbe() { return m_pProbe; }
    void SetProbe(CProbe* _pProbe) { m_pProbe = _pProbe; }

public:
    CStartLevel* GetStartLevel() { return m_pStartLevel; }

    // Battle에 필요한 내용들
public:
    int GetCurrentTexNum() { return m_iCurrentTexNum; }
    void SetCurrentTexNum(int _Num) { m_iCurrentTexNum = _Num; }

    CTexture* GetCurrentBattleTex()  { return m_pBattleTex[m_iCurrentTexNum]; }
    void SetRenderSpeed(float _Speed) { m_fRenderSpeed = _Speed; }
    
    Vec2 GetRenderEndPos() { return m_vRenderEndPos; }
    void SetRenderEndPos(Vec2 _EndPos) { m_vRenderEndPos = _EndPos; }

    void SetBattleMoveAttribute(Battle_Move_Attribute _State) { m_eBattleMoveAttribute = _State; }
    Battle_Move_Attribute GetBattleMoveAttribute() { return m_eBattleMoveAttribute; }

    Vec2 GetCurrentLook() { return m_vCurrentLook; }

    void SetPokemonSummoned(bool _State) { m_bPokemonSummoned = _State; }

    void ResetBallPos() { m_iBallX = 125; m_iBallY = 198; m_fBallFallSpeed = 200.f; }





public:
    CLONE(CCharacter);

public:
    CCharacter();
    ~CCharacter();
};

