#pragma once
#include "CObj.h"

class CTexture;
class CLevel;
class CStartLevel;

enum class Pokemon_Render_Atrribute
{
    MOVE_LEFT,
    MOVER_RIGHT,
    MOVE_DOWN,
    SUMMON,
    NONE,
};

struct Skill_Info
{
    wstring s_Name;
    int     s_MaxPP;
    int     s_CurPP;
};

class CPokemon :
    public CObj
{
protected:
    wstring                 m_sInventoryTrexture;
    //CTexture* m_pInventoryTexture;
    CTexture*                m_pBattleTexture;
    CTexture*                m_pBattleTextureMine;
    Vec2                     m_vOffset;
    CStartLevel*             m_pStartLevel;
    Vec2                     m_vRenderStartPos;
    Vec2                     m_vRenderEndPos;
    Pokemon_Render_Atrribute m_eRnderAttribute;
    float                    m_fRenderSpeed;
    bool                     m_bBattlePrintHealthAvailable;
    Vec2                     m_vHealthBarPos;
    Vec2                     m_vHealthBarEndPos;

    Vec2                     m_vPokemonOffset;

    CTexture* m_pHealthPanelTex;
    CTexture* m_pHealthBarTex;
    CTexture* m_pEXPTex;

    Skill_Info              m_aSkillSet[4];


   
    int m_iHPMax;
    int m_iCurrentHP;
    int m_iEXPMax;
    int m_iCurrentEXP;
    int m_iLevel;

    int          m_iHauntedExp;
    wstring      m_sHauntedExp;

   /* bool m_bGameSceneChanged;*/

public:
    virtual void tick() override;
    virtual void render(HDC _dc) override;
    virtual void BeginOverlap(CCollider* _pOther) override;

public:
    int GetHPMax() { return m_iHPMax; }
    void SetHPMax(int _HpMax) { m_iHPMax = _HpMax; }

    int GetEXPMax() { return m_iEXPMax; }
    void SetEXPMax(int _EXPMax) { m_iEXPMax = _EXPMax; }

    int GetCurrentHP() { return m_iCurrentHP; }
    void SetCurrentHP(int _Hp) { m_iCurrentHP = _Hp; }

    int GetCurrentEXP() { return m_iCurrentEXP; }
    void SetCurrentEXP(int _EXP) { m_iCurrentEXP = _EXP; }

    int GetLevel() { return m_iLevel; }
    void SetLevel(int _Level){ m_iLevel = _Level; }

    void SetPokemonOffset(Vec2 _Pos) { m_vPokemonOffset = _Pos; }

   // CTexture* GetInventoryTexture() { return m_pInventoryTexture; }
   // void SetInventoryTexture(CTexture* _InventoryTexture) { m_pInventoryTexture = _InventoryTexture; }

    wstring GetInventoryTexture() { return m_sInventoryTrexture; }
    void SetInventoryTexture(const wstring& _InventoryTexture) { m_sInventoryTrexture = _InventoryTexture; }

    Vec2 CurrentGamePos();

    void SetOffset(Vec2 _vPos) { m_vOffset = _vPos; }
    Vec2 GetOffset() { return m_vOffset; }

    CStartLevel* GetStartLevel() { return m_pStartLevel; }

public:
    void SetRenderAttribute(Pokemon_Render_Atrribute _Attribute) { m_eRnderAttribute = _Attribute;}
    Pokemon_Render_Atrribute GetRenderAttribute() { return m_eRnderAttribute; }

    void SetRenderStartPos(Vec2 _Position) { m_vRenderStartPos = _Position; }
    void SetRenderEndPos(Vec2 _Position) { m_vRenderEndPos = _Position; }
    Vec2 GetRenderStartPos() { return m_vRenderStartPos; }
    Vec2 GetRenderEndPos() { return m_vRenderEndPos; }
    void SetRenderSpeed(float _Speed) { m_fRenderSpeed = _Speed; }
    float GetRenderSpeed() { return m_fRenderSpeed; }
    
    
    Vec2 GetHealthBarPos() { return m_vHealthBarPos; }
    void SetHealthBarPos(Vec2 _Pos) { m_vHealthBarPos = _Pos; }
    void SetHealthBarEndPos(Vec2 _Pos) { m_vHealthBarEndPos = _Pos; }
    void SetHealthPanelTex(CTexture* _tex) { m_pHealthPanelTex = _tex; }
    void SetHealtBarTex(CTexture* _tex) { m_pHealthBarTex = _tex; }
    void SetEXPTex(CTexture* _tex) { m_pEXPTex = _tex; }

    int GetHauntedExp() { return m_iHauntedExp; }
    void SetHauntedExp(int _num) { m_iHauntedExp = _num; }

    wstring GetWHauntedExp() { return m_sHauntedExp; }
    void SetWHauntedExp(wstring _num) { m_sHauntedExp = _num; }

    void SetBattlePrintHealth(bool _State) { m_bBattlePrintHealthAvailable = _State; }

    void SkillSetInit();

    Skill_Info* GetSkillSet() { return m_aSkillSet; }
   
    



    /*void SetGameStateChanged(bool _state) { m_bGameSceneChanged = _state; }
    bool GetGameStateChanged() { return m_bGameSceneChanged; }*/

public:
    void Create_Pokemon(const wstring& _strKey, CTexture* _BattleTexture, int _MaxHP, int _Level, Vec2 _vPos, Vec2 _MiniPokemonOffset);

public:
    CLONE_DEACTIVATE(CPokemon);

public:
    CPokemon();
    ~CPokemon();


};

