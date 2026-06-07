#pragma once
#include "CObj.h"

class CItem;
class CTile;
class CNPC;

class CTile :
    public CObj
{
private:
    CTexture*       m_pAtlas;
    //int             m_iImgIdx;
    Vec2            m_vTextureStartPos;
    MAP_NAME        m_eMapName;
    TILE_TYPE       m_eTileType;
    bool            m_bItemContain;
    bool            m_bNPCContain;
    bool            m_bColliderUse;
    bool            m_bTeleportUse;

    int             m_TPX;
    int             m_TPY;
    CItem*          m_pItem;
    CTile*          m_pTP; // TPÀ§Ä¡
    

public:
    CTexture* GetAtlas() { return m_pAtlas; }
    void SetAtlas(CTexture* _pAtlas) { m_pAtlas = _pAtlas; }
   // void SetImgIdx(int _imgidx);
    //void AddImgIdx();

    virtual void tick();
    virtual void render(HDC _dc);
    
    void Save(FILE* _pFile);
    void Load(FILE* _pFile);

public:
    void SetTextureStartPos(Vec2 _StartPos) { m_vTextureStartPos = _StartPos; }
    Vec2 GetStartPos() { return m_vTextureStartPos; }

public:
    void SetMapName(MAP_NAME _MapName) { m_eMapName = _MapName; }
    MAP_NAME GetMapName() { return m_eMapName; }

public:
    void SetTileType(TILE_TYPE _TileType) { m_eTileType = _TileType; }
    TILE_TYPE GetTileType() { return m_eTileType; }

public:
    void SetItemContain(bool _state) { m_bItemContain = _state; }
    bool GetItemContain() { return m_bItemContain;  }

    void SetNPCContain(bool _state) { m_bNPCContain = _state; }
    bool GetNPCContain() { return m_bNPCContain; }

    void SetItem(CItem* _ItemName) { m_pItem = _ItemName; }
    CItem* GetItem() { return m_pItem; }

    void SetTP(CTile* _TPTile) { m_pTP = _TPTile; }
    CTile* GetTP() { return m_pTP; }

    void SetColliderUse(bool _state) { m_bColliderUse = _state; }
    bool GetCollideruse() { return m_bColliderUse; }

    void SetTelePortUse(bool _state) { m_bTeleportUse = _state; }
    bool GetTelePortUse() { return m_bTeleportUse; }

    int GetTPX() { return m_TPX; }
    int GetTPY() { return m_TPY; }

    void SetTPX(int _TPX) { m_TPX = _TPX; }
    void SetTPY(int _TPY) { m_TPY = _TPY; }
  


public:
    CLONE(CTile);

public:
    CTile();
    ~CTile();
};

