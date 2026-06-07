#pragma once
#include "CHUD.h"

class CBagList;
class CTexture;
class CItem;

class CInventory :
    public CHUD
{
private:
    CBagList* m_pBagList[(UINT)BAG_TAB::END];
    
public:
    virtual void render(HDC _dc) override;
    virtual void tick() override;

public:
    void AddItem_BallTap(BAG_TAB _Tab, CItem* _Item, int _Count);

public:
    void ToMainMenu();

public:
    CInventory();
    ~CInventory();
};

