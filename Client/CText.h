#pragma once
#include "CObj.h"

class CTexture;

typedef void(CEntity::* DELEGATE_FUNC)(void);

class CText :
    public CObj
{
private:
    map<const wchar_t, const wchar_t*> m_Map;

    DELEGATE_FUNC m_pDelegate;
    CEntity* m_pEntity;
    bool     m_bDelegateUse;

    CTexture* m_pPanelTexture;
    Vec2 m_vPanelPos;

    wstring m_AllText;
    int m_iAllTextIndex;
    int m_iAllTexAccIndex;

    char m_array1[25];
    char m_array2[25];

    wstring m_CurrentChar;
    int m_CurrentIndex;
    Vec2 m_vCurrentPrintStartPos;
    Vec2 m_vCurrentPrintInitialPos;

    bool m_bPanelprinted;
    bool m_bTextInFirstLine;
    bool m_bIsTextEnded;

    bool        m_bChooseGameState;
    GAME_STATE  m_eWantGameState;

private:
    wchar_t m_FirstLine[35];
    int m_CurrentFirstLinePos;
    int m_CurrentSecondLinePos;
    int m_FirstLineIndex;
    int m_SecondLineIndex;

    wchar_t m_SecondLine[35];

private:
    vector<wstring> m_vVariable;
    int m_CurrentVariablePos;
    int m_CurrentAccVariablePos;

// DT와 관련된 변수들
private:
    int m_FirstLineLimitIndex;
    int m_SecondLineLimitIndex;
    int m_MaxIndex;
    float m_fMaxTime;
    bool m_CurrentTextAllPrinted;

public:
    CTexture* GetPanelTexture() { return m_pPanelTexture; }
    void SetPanelTexture(CTexture* _pTexture) { m_pPanelTexture = _pTexture; }

public:
    void init(const wstring& _strRelativePath, vector<wstring> _Variable);
    void EnterLane();

public:
    bool GetChooseGameState() { return m_bChooseGameState; }
    void SetChooseGameState(bool _state) { m_bChooseGameState = _state; }

    GAME_STATE GetWantGameState() { return m_eWantGameState; }
    void SetWantGameState(GAME_STATE _state) { m_eWantGameState = _state; }
    void SetCurrentPrintStartPos(Vec2 _vPos) { m_vCurrentPrintStartPos = _vPos; }
    void SetCurrentPrintInitialPos(Vec2 _vPos) { m_vCurrentPrintInitialPos = _vPos; }

public:
    void SetMap(map<const wchar_t, const wchar_t*> _map) { m_Map = _map; }
    map<const wchar_t, const wchar_t*> GetMap() { return m_Map; }

public:
    virtual void tick();
    virtual void render(HDC _dc);

public:
    void CalculateShowText();
    void ResetTimer();

public:
    void SetEntity(CEntity* _entity) { m_pEntity = _entity; }
    void SetDelegateFunc(DELEGATE_FUNC _func) { m_pDelegate = _func; }
    void SetDelegateUse(bool _State) { m_bDelegateUse = _State; }

    

    CLONE_DEACTIVATE(CText);

public:
    CText();
    ~CText();
};
    


