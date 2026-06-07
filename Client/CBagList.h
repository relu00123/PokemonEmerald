#pragma once
#include "CHUD.h"

class CItem;

class CBagList :
    public CHUD
{
private:
    list<std::pair<CItem*, int>> m_lItems;
        
public:
    virtual void render(HDC _dc) override;
    virtual void tick() override;

public:
    void AddItem(CItem* _Item, int _Count);
    void ClickItem(int _Index);
    void DeleteItem(int _Index);


public:
    CBagList();
    ~CBagList();
};

