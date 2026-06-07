#pragma once
#include "CObj.h"

class CTexture;

class CItem :
    public CObj
{
protected:
    CTexture* m_pTexture;
    CTexture* m_pInventoryTexture;
    CTexture* m_pInventoryDesTex;
    Vec2      m_vTextureStrartPos;
    wstring   m_wprice;
    int       m_iprice;
    BAG_TAB   m_eBagType;

public:
    CTexture* GetTexture(void) { return m_pTexture; }
    void SetTexture(CTexture* _pTexture) { m_pTexture = _pTexture; }

    CTexture* GetInventoryTexture(void) { return m_pInventoryTexture; }
    void SetInventoryTexture(CTexture* _pTexture) { m_pInventoryTexture = _pTexture; }

    CTexture* GetInventoryDesTex(void) { return m_pInventoryDesTex; }
    void SetInventoryDesTex(CTexture* _pTexture) { m_pInventoryDesTex = _pTexture; }

    Vec2 GetTextureStartPos(void) { return m_vTextureStrartPos; }
    void SetTextureStartPos(Vec2 _StartPos) { m_vTextureStrartPos = _StartPos; }

    wstring GetWprice() { return m_wprice; }
    int     Getprice() { return m_iprice; }

    BAG_TAB GetBagType() { return m_eBagType; }

    
public:
    void ClickedInInventory();
    virtual void ItemUse();

public:
    virtual void tick();
    virtual void render(HDC _dc);

public:

    CLONE(CItem);

public:
    CItem();
    ~CItem();
};

