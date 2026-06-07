#pragma once
#include "CItem.h"
class CPotion :
    public CItem
{
public:
    CPotion();
    ~CPotion();

public:
    virtual void ItemUse();

public:
    CLONE(CPotion);
};

