#pragma once
#include "CObj.h"

typedef void(CEntity::* DELEGATE_HUD)(void);

class CTexture;
class CPokemon;
class CStartLevel;

class CHUD :
    public CObj
{
protected:
    CTexture*    m_pTexture;
    CTexture*    m_pArrowTexture;
    CStartLevel* m_pStartLevel;
    int       m_iMaxIndex;
    int       m_iIndex;
    

    //wchar_t TempStr[3];

    vector<Vec2> m_vArrowPos;
    vector<DELEGATE_HUD> m_vpDelegateFunc;
    vector<CEntity*> m_vpEntity;
    vector<CPokemon*> m_vpPokemon;

    HUD_STATE m_eHudState;

    int     m_iSelectIndex1;
    int     m_iSelectIndex2;

public:
    CTexture* GetTexture() { return m_pTexture; }
    void SetTexture(CTexture* _pTexture) { m_pTexture = _pTexture; }

    int GetIndex() { return m_iIndex; }
    void PlusIndex() { if (m_iIndex + 1 <= m_iMaxIndex) m_iIndex += 1; }
    void PlusIndexRotate() { m_iIndex = ((m_iIndex + 1) % (m_iMaxIndex + 1)); }
    void MinusIndex() { if (m_iIndex - 1 >= 0) m_iIndex -= 1; }
    void MinusIndexRotate() { m_iIndex -= 1; if (m_iIndex < 0) m_iIndex = m_iMaxIndex; }

    void SetMaxIndex(int _MaxIndex) { m_iMaxIndex = _MaxIndex; }
    int GetMaxIndex() { return m_iMaxIndex; }

public:
    void AddArrow(Vec2 _vNewArrowPos);
    void AddInitialArrow(Vec2 _vNewArrowPos);

    void AddPokemon(CPokemon* _Pokemon);
    void SwapPokemon(int index1, int index2);

    void SetHUDState(HUD_STATE _estate) { m_eHudState = _estate; }
    HUD_STATE GetHUDState() { return m_eHudState; }

    vector<CPokemon*> GetPokemonVector() { return m_vpPokemon; }
    void ToPokemonInventory();
    void CustomItoA(HDC _dc, int _index, int _ChangeNumber, int _OffsetX, int _OffsetY);
    void CustomItoA2(HDC _dc, Vec2 _StartPos, int _ChangeNumber, int _OffsetX, int _OffsetY);

public:
    void SetStartLevel(CStartLevel* _StartLevel) { m_pStartLevel = _StartLevel; }
    CStartLevel* GetStartLevel() { return m_pStartLevel; }

public:
    vector<Vec2> GetArrow() { return m_vArrowPos; }
    CTexture* GetArrowTexture() { return m_pArrowTexture; }

    vector<CEntity*> GetEntity() { return m_vpEntity; }
    vector<DELEGATE_HUD> GetDelegateFunc() { return m_vpDelegateFunc; }
    



public:
    void EndMenu(void);
    void ToMainMenu(void);
    void DoNothing(void);
    void CloseWhatToDo(void);
    void BattleCloseWhatToDo(void);
    void ChoosedPockemon(void);
    void ChangePokemon(void);
    virtual void ToCharInventory(void);

    void SelectIndex1(int _index) { m_iSelectIndex1 = _index; }
    void SelectIndex2(int _index) { m_iSelectIndex2 = _index; }
   

public:
    void AddDelegateFunc(CEntity* _pInst, DELEGATE_HUD _pFunc);
    void SwapNextSelect(int _index1, int _index2);


    void FocusPokemonRender(HDC _dc); 
    void PokemonRender(HDC _dc);
    void ChangePokemonRender(HDC _dc);

public:
    virtual void tick();
  
    virtual void render(HDC _dc);

    CLONE_DEACTIVATE(CHUD);

public:
    CHUD();
    ~CHUD();
};

