#pragma once
#include "CObj.h"


class CFrontTile :
    public CObj
{
    private:
        CTexture*       m_pAtlas;
        Vec2            m_vTextureStartPos;
        MAP_NAME        m_eMapName;
        TILE_TYPE       m_eTileType;
        bool            m_bColliderUse;

        CTexture* m_pOnGrassTex;
        CTexture* m_pMagentaTex;

    public:
        void SetAtlas(CTexture* _pAtlas) { m_pAtlas = _pAtlas; }
        virtual void tick();
        virtual void render(HDC _dc);

        void Save(FILE* _pFile);
        void Load(FILE* _pFile);

        void SetColliderUse(bool _State) { m_bColliderUse = _State; }

    public:
        void SetTextureStartPos(Vec2 _StartPos) { m_vTextureStartPos = _StartPos; }
        Vec2 GetStartPos() { return m_vTextureStartPos; }

    public:
        void SetMapName(MAP_NAME _MapName) { m_eMapName = _MapName; }
        MAP_NAME GetMapName() { return m_eMapName; }

    public:
        void SetTileType(TILE_TYPE _TileType) { m_eTileType = _TileType; }
        TILE_TYPE GetTileType() { return m_eTileType; }

        virtual void BeginOverlap(CCollider* _pOther);
        virtual void OnOverlap(CCollider* _pOther);
        virtual void EndOverlap(CCollider* _pOther);

    public:
        CLONE_DEACTIVATE(CFrontTile);

    public:
        CFrontTile();
        ~CFrontTile();
    

};

