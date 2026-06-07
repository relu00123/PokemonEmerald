#pragma once
#include "CObj.h"

class CTexture;

class CNPC :
    public CObj
{
private:
    CTexture* m_pTexture;
    NPC_TYPE  m_eNPCType;
    COLLIDER_TYPE m_eColliderType;


public:
    CTexture* GetTexture() { return m_pTexture; }
    void SetTexture(CTexture* _pOther) { m_pTexture = _pOther; }

    void SetNPCType(NPC_TYPE _eNPCType) { m_eNPCType = _eNPCType; }
    NPC_TYPE GetNPCType() { return m_eNPCType; }

    void SetColliderType(COLLIDER_TYPE _type) { m_eColliderType = _type;}
    COLLIDER_TYPE GetColliderType() { return m_eColliderType; }

public:
    virtual void tick();
    virtual void render(HDC _dc);

public:
    virtual void BeginOverlap(CCollider* _pOther);
    virtual void OnOverlap(CCollider* _pOther);
    virtual void EndOverlap(CCollider* _pOther);

public:
    void Save(FILE* _pFile);
    void Load(FILE* _pFile);

    CLONE_DEACTIVATE(CNPC);

public:
    CNPC();
    ~CNPC();
};

