#pragma once
#include "CHUD.h"


class CItem;

struct Store_Item_Info
{
    wstring Item_Name;
    wstring wprice;
    int     iprice;
};

enum class Buy_Step
{
    Choose_Sell_Buy,
    Buying,
    STEP_3,
};



class CStore :
    public CHUD
{
private:
    CItem*          m_aItem[3];
    Buy_Step        m_eStep;
    CHUD*           m_pBuyHUD;
    CHUD*           m_pCheckHUD;
    int             m_iQuantity;

public:
    virtual void render(HDC _dc) override;
    virtual void tick() override;


public:
    void ToItemBuy();
    void ToItemBuyFinalCheck();
    void DetailToStoreSelectItem();
    

    void ClickItem(int _Index);
    void BuyItem(int _Index);
public:
    CStore();
    ~CStore();
};


 