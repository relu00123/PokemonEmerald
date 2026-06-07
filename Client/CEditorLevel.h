#pragma once
#include "CLevel.h"

class CButton;
class CMouse;
class CTexture;
class CTile;

enum class EDITOR_MODE
{
    TILE,
    ANINATION,
    OBJECT,
    NONE,
};


class CEditorLevel :
    public CLevel
{
private:
    HMENU           m_hMenu;
    EDITOR_MODE     m_eMode;
    CButton*        m_TextureChoose[30];
    CMouse*         m_pMouse;

    int     m_iPageNum;
    CTexture* m_pCurrentTileTexture;
    vector<std::pair<int, int>> Index;

    // 어떤 Tileset의 Button을 저장하기 위한 용도로 사용
    CButton* m_CurrentButton;

    // Portal 관련
    CTile*            m_vTPPosition[2];


private:
    int m_iCreatedMapCount;
    vector<tCreatedTileInfo> m_vCreatedMapInfo;


public:
    virtual void init() override;
    virtual void tick() override;
    virtual void Enter() override;
    virtual void Exit() override;

public:
    void AddCreatedMap(UINT _xSize, UINT _ySize, int _StartXPos, int _StartYPos, MAP_NAME _MapName);

    void CreateColliderType(CObj* _pObj, COLLIDER_TYPE _eType);
    void CreateColliderTypeMini(CObj* _pObj, COLLIDER_TYPE _eType);
    void FrontCreateColliderType(CObj* _pObj, COLLIDER_TYPE _eType);
   

private:
    void update();
    void tile_update();
    void animation_update();
    void object_update();
    void CreateUI();

public:
    void SaveTile();
    void LoadTile();

public:
    void ChangeButtonTextures(CButton* _pButton);
    void PlusPageNum(); 
    void MinusPageNum();  
    int GetPageNum() { return m_iPageNum; }
    void SetPageNum(int _SetNumber) { m_iPageNum = _SetNumber; }

public:
    void SetCreatedMapCount(int _number) { m_iCreatedMapCount = _number; }
    void ClearCreatedMapInfo() { m_vCreatedMapInfo.clear(); }

public:
    CEditorLevel();
    ~CEditorLevel();


    friend class CStartLEvel;
};

