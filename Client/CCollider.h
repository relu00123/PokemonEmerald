#pragma once
#include "CComponent.h"



class CCollider :
    public CComponent
{
private:
    Vec2            m_vOffsetPos;
    Vec2            m_vFinalPos;
    Vec2            m_vScale;
    int             m_iOverlapCount;
    COLLIDER_TYPE   m_eColliderType;



public:
    void SetOffsetPos(Vec2 _vOffsetPos) { m_vOffsetPos = _vOffsetPos; }
    void SetScale(Vec2 _vScale) { m_vScale = _vScale; }

    Vec2 GetOffsetPos() { return m_vOffsetPos; }
    Vec2 GetScale() { return m_vScale; }
    

    Vec2 GetFinalPos() { return m_vFinalPos; }

    void SetColliderType(COLLIDER_TYPE _eType) { m_eColliderType = _eType; }
    COLLIDER_TYPE GetColliderType() { return m_eColliderType; }

public:
    virtual void tick() override;
    virtual void final_tick() override;
    virtual void render(HDC _dc);

public:
    void BeginOverlap(CCollider* _pOther);
    void OnOverlap(CCollider* _pOther);
    void EndOverlap(CCollider* _pOther);

public:
    CLONE(CCollider);

public:
    CCollider(CObj* _pOwner);
    CCollider(const CCollider& _other);
    ~CCollider();
};

