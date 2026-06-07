#pragma once
#include "CUI.h"

class CEditorLevel;
class CTexture;

typedef void(*TestFuncType)(void);

typedef void(CEntity::*DELEGATE)(void);

typedef void(CEntity::* DELEGATE_BUTTON)(CButton*);




class CButton :
    public CUI
{
private:   
    CTexture*       m_pPressedTex;
    CTexture*       m_pHighlightTex;

    bool            m_bUsingTileImg;
    UINT            m_iXStart;
    UINT            m_iYStart;
    TILE_TYPE       m_eTileType;

    // Call Back
    TestFuncType    m_pFunc;

    // Delegate
    CEntity*        m_pInst;
    DELEGATE        m_pDelegateFunc;
    DELEGATE_BUTTON m_pDelegateFunc_Button;

 



public:
    void SetCallBack(TestFuncType _pCallBack) { m_pFunc = _pCallBack; }
    void SetDelegate(CEntity* _pInst, DELEGATE _Func)
    {
        m_pInst = _pInst;
        m_pDelegateFunc = _Func;
    }
    void SetDelegate_Button(CEntity* _pInst, DELEGATE_BUTTON _Func)
    {
        m_pInst = _pInst;
        m_pDelegateFunc_Button = _Func;
    }

public:  
    void SetHighlightTex(CTexture* _pTex) { m_pHighlightTex = _pTex;}
    void SetPressedTex(CTexture* _pTex) { m_pPressedTex = _pTex; }

    virtual void render(HDC _dc);

public:
    bool GetUsingTileImage() { return m_bUsingTileImg; }
    void SetUsingTileImage(bool _SetType) { m_bUsingTileImg = _SetType; }

    Vec2 GetTileStartPos() { return Vec2(m_iXStart, m_iYStart); }
    void SetTileStartPos(UINT _iXStart, UINT _iYStart) { m_iXStart = _iXStart; m_iYStart = _iYStart; }

    TILE_TYPE GetTileType() { return m_eTileType; }
    void SetTileType(TILE_TYPE _TileType) { m_eTileType = _TileType; }

public:
    void HoldTextInfo();



private:
    virtual void MouseLbtnClicked();

public:
    CLONE(CButton);

public:
    CButton();
    ~CButton();
};

