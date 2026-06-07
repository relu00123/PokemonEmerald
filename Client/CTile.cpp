#include "pch.h"
#include "CTile.h"

#include "CResMgr.h"
#include "CTexture.h"
#include "CItem.h"
#include "CCollider.h"

CTile::CTile()
	: m_pAtlas(nullptr)
	//, m_iImgIdx(-1)
	, m_vTextureStartPos{}
	, m_eMapName(MAP_NAME::NONE)
	, m_eTileType(TILE_TYPE::NONE)
	, m_pItem(nullptr)
	, m_bColliderUse(false)
	, m_bItemContain(false)
	, m_bNPCContain(false)
	, m_pTP(nullptr)
{

}

CTile::~CTile()
{
	//CObj::~CObj();
}

void CTile::tick()
{
	CObj::tick();
}

void CTile::render(HDC _dc)
{
	/*if (-1 == m_iImgIdx || m_pAtlas == nullptr)
		return;*/

	Vec2 vPos = CCamera::GetInst()->GetRenderPos(GetPos());

	//int iMaxCol = m_pAtlas->Width() / TILE_SIZE;

	/*int iCurRow = m_iImgIdx / iMaxCol;
	int iCurCol = m_iImgIdx % iMaxCol;*/

	if (m_pAtlas == nullptr)
	{
		Rectangle(_dc
			, (int)(vPos.x)
			, (int)(vPos.y)
			, (int)(vPos.x + TILE_SIZE)
			, (int)(vPos.y + TILE_SIZE));
	}

	else
	{
		BitBlt(_dc
			, (int)vPos.x
			, (int)vPos.y
			, TILE_SIZE, TILE_SIZE
			, m_pAtlas->GetDC()
			, (int)m_vTextureStartPos.x
			, (int)m_vTextureStartPos.y
			, SRCCOPY);
	}

	CObj::render(_dc);

}

void CTile::Save(FILE* _pFile)
{
	// 위치
	Vec2 vPos = GetPos();
	fwrite(&vPos, sizeof(Vec2), 1, _pFile);

	// 아틀라스 이미지 정보
	bool bAtlas = m_pAtlas;
	fwrite(&bAtlas, sizeof(bool), 1, _pFile);

	if (bAtlas)
	{
		// 키값 저장,
		wstring strKey = m_pAtlas->GetKey();
		SaveWString(strKey, _pFile);		

		// 상대경로 저장,
		wstring strRelativePath = m_pAtlas->GetRelativePath();
		SaveWString(strRelativePath, _pFile);

		// Texture 시작 위치 저장
		Vec2 TextureStartPos = GetStartPos();
		fwrite(&TextureStartPos, sizeof(Vec2), 1, _pFile);

		//// MapName 저장
		//MAP_NAME MapName = GetMapName();
		//fwrite(&MapName, sizeof(MAP_NAME), 1, _pFile);

		// Tile type 저장
		int TileType = (int)m_eTileType;
		fwrite(&TileType, sizeof(int), 1, _pFile);

		// Tile에 Object가 있었는지 없었는지 저장
		fwrite(&m_bItemContain, sizeof(bool), 1, _pFile);

		if (m_bItemContain)
		{
			// Texture 시작 위치 저장
			Vec2 TextureStartPos = m_pItem->GetTextureStartPos();
			fwrite(&TextureStartPos, sizeof(Vec2), 1, _pFile);

			// 아이템의 위치
			Vec2 ItemPos = m_pItem->GetPos();
			fwrite(&ItemPos, sizeof(Vec2), 1, _pFile);

			// 아이템의 texture 키값
			wstring strKey = m_pItem->GetTexture()->GetKey();
			SaveWString(strKey, _pFile);

			// 아이템 texture의 상대경로 저장
			wstring strRelativePath = m_pItem->GetTexture()->GetRelativePath();
			SaveWString(strRelativePath, _pFile);

			// 아이템 Texture의 rednering 시작 위치 저장
			Vec2 ItemTextureStartPos = m_pItem->GetTextureStartPos();
			fwrite(&ItemTextureStartPos, sizeof(Vec2), 1, _pFile);

		}

		fwrite(&m_bNPCContain, sizeof(bool), 1, _pFile);

		fwrite(&m_bTeleportUse, sizeof(bool), 1, _pFile);

		if (m_bTeleportUse)
		{
			//m_TPX = m_pTP->GetPos().x;
			//m_TPY = m_pTP->GetPos().y;
			fwrite(&m_TPX, sizeof(int), 1, _pFile);
			fwrite(&m_TPY, sizeof(int), 1, _pFile);
		}
		

		
		fwrite(&m_bColliderUse, sizeof(bool), 1, _pFile);

		if (m_bColliderUse)
		{
			int ColliderType = int(GetCollider()->GetColliderType());
			fwrite(&ColliderType, sizeof(int), 1, _pFile);
		}
		

	}
}

void CTile::Load(FILE* _pFile)
{
	// 위치
	Vec2 vPos;
	fread(&vPos, sizeof(Vec2), 1, _pFile);
	SetPos(vPos);

	// 아틀라스 이미지 정보
	bool bAtlas = false;
	fread(&bAtlas, sizeof(bool), 1, _pFile);

	if (bAtlas)
	{

		// 키값, 상대경로 불러오기
		wstring strKey, strRelativePath;
		LoadWString(strKey, _pFile);
		LoadWString(strRelativePath, _pFile);
		m_pAtlas = CResMgr::GetInst()->LoadTexture(strKey, strRelativePath);

		// Texture 시작위치 지정하기
		Vec2 TextureStartPos;
		fread(&TextureStartPos, sizeof(Vec2), 1, _pFile);
		SetTextureStartPos(TextureStartPos);

		// 스케일 지정하기
		SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));

		// Tile type 저장
		int TileType;
		fread(&TileType, sizeof(int), 1, _pFile);
		m_eTileType = (TILE_TYPE)TileType;

		// 타일에 아이템이 있었는지 없었는지 불러오기
		fread(&m_bItemContain, sizeof(bool), 1, _pFile);

		if (m_bItemContain)
		{
			// Texture 시작 위치 불러오기
			Vec2 TextureStartPos;
			fread(&TextureStartPos, sizeof(Vec2), 1, _pFile);
			
			// 아이템의 위치
			Vec2 ItemPos;
			fread(&ItemPos, sizeof(Vec2), 1, _pFile);

			// 아이템의 texture 키값
			wstring strKey;
			LoadWString(strKey, _pFile);

			// 아이템 texture의 상대경로 저장
			wstring strRelativePath;
			LoadWString(strRelativePath, _pFile);

			// 아이템 Texture의 rednering 시작 위치 저장
			Vec2 ItemTextureStartPos;
			fread(&ItemTextureStartPos, sizeof(Vec2), 1, _pFile);

			CItem* NewItem = new CItem;

			CTexture* texture = CResMgr::GetInst()->LoadTexture(strKey ,strRelativePath);
			
			NewItem->SetTexture(texture);
			NewItem->SetTextureStartPos(TextureStartPos);
			Instantiate(NewItem, ItemPos, LAYER::ITEM);
			SetItemContain(true);
			SetItem(NewItem);

		}

		fread(&m_bNPCContain, sizeof(bool), 1, _pFile);

		fread(&m_bTeleportUse, sizeof(bool), 1, _pFile);

		if (m_bTeleportUse)
		{
			
			fread(&m_TPX, sizeof(int), 1, _pFile);
			fread(&m_TPY, sizeof(int), 1, _pFile);
		}

		fread(&m_bColliderUse, sizeof(bool), 1, _pFile);

		if (m_bColliderUse)
		{
			CreateCollider();
			GetCollider()->SetScale(Vec2((float)TILE_SIZE -1.1f, (float)TILE_SIZE -1.1f));
			GetCollider()->SetOffsetPos(Vec2((float)TILE_SIZE / 2 +0.5f  , (float)TILE_SIZE / 2 + 0.5f  ));
		}

		if (m_bColliderUse)
		{
			int ColliderType;
			fread(&ColliderType, sizeof(int), 1, _pFile);
			GetCollider()->SetColliderType(COLLIDER_TYPE(ColliderType));

			if (COLLIDER_TYPE(ColliderType) == COLLIDER_TYPE::GRASS)
			{
				GetCollider()->SetScale(Vec2((float)TILE_SIZE / 2, (float)TILE_SIZE / 2));
			}
		}

		 
	}


}

