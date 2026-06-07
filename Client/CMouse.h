#pragma once
#include "CObj.h"

class CTexture;

class CMouse :
    public CObj
{
private:
    CTexture* m_pTexture;
    UINT      m_iXSize;
    UINT      m_iYSize;
    Vec2      m_vTextureStartPos;
    TILE_TYPE m_eTileType;



public:
   /* virtual void BeginOverlap(CCollider* _pOther);
    virtual void OnOverlap(CCollider* _pOther);
    virtual void EndOverlap(CCollider* _pOther);*/

public:
    void SetTexture(CTexture* _pTexture) { m_pTexture = _pTexture; }
    void SetXSize(UINT _XSize) { m_iXSize = _XSize; }
    void SetYSize(UINT _YSize) { m_iYSize = _YSize; }
    void SetTextureStartPos(Vec2 _StartPos) { m_vTextureStartPos = _StartPos; }
    void SetTileType(TILE_TYPE _TileType) { m_eTileType = _TileType; }

    CTexture* GetTexture() { return m_pTexture; }
    UINT GetXSize() { return m_iXSize; }
    UINT GetYSize() { return m_iYSize; }
    Vec2 GetStartPos() { return m_vTextureStartPos; }
    TILE_TYPE GetTileType() { return m_eTileType; }

public:
    virtual void tick();
    virtual void render(HDC _dc);

    CLONE_DEACTIVATE(CMouse);

public:
    CMouse();
    ~CMouse();
};

