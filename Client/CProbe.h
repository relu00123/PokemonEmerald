#pragma once
#include "CObj.h"
class CProbe :
    public CObj
{
private:
    bool IsCollided;
    bool PokemonReceived;

public:
    virtual void tick();
    virtual void render(HDC _dc);

public:
    virtual void BeginOverlap(CCollider* _pOther);
    virtual void OnOverlap(CCollider* _pOther);
    virtual void EndOverlap(CCollider* _pOther);

    CLONE_DEACTIVATE(CProbe);

public:
    CProbe();
    ~CProbe();
};

