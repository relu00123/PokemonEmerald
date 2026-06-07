#include "pch.h"
#include "CFrontTile.h"
#include "CTexture.h"
#include "CResMgr.h"
#include "CLevelMgr.h"
#include "CEngine.h"
#include "CCollider.h"
#include "CAnimator.h"
#include "CAnimation.h"



CFrontTile::CFrontTile()
	: m_pAtlas(nullptr)
	, m_vTextureStartPos{}
	, m_eMapName(MAP_NAME::NONE)
	, m_eTileType(TILE_TYPE::NONE)
{

	m_pMagentaTex = CResMgr::GetInst()->FindTexture(L"Magenta_Tile");
	m_pOnGrassTex = CResMgr::GetInst()->LoadTexture(L"On_Grass", L"texture\\On_Grass.bmp");
}

CFrontTile::~CFrontTile()
{
}


void CFrontTile::tick()
{
	CObj::tick();
}

void CFrontTile::render(HDC _dc)
{
	


	Vec2 vPos = CCamera::GetInst()->GetRenderPos(GetPos());

	// 충돌체를 그린다.
	// 필요한 펜과 브러시를 만든다(또는 가져온다)	
	//HPEN hPen = nullptr;

	//hPen = CEngine::GetInst()->GetPen(PEN_TYPE::YELLOW);


	//HBRUSH hNullBrush = (HBRUSH)GetStockObject(NULL_BRUSH);

	//// DC 의 기존 펜과 브러시를 새로 가져온 것들로 대체한다
	//HPEN hOriginPen = (HPEN)SelectObject(_dc, hPen);
	//HBRUSH hOriginBrush = (HBRUSH)SelectObject(_dc, hNullBrush);

	// 

	//// 사각형 그리기
	//Rectangle(_dc
	//	, (int)(vPos.x)
	//	, (int)(vPos.y)
	//	, (int)(vPos.x + TILE_SIZE)
	//	, (int)(vPos.y + TILE_SIZE));

	//// DC 의 GDI 오브젝트들을 기존의 펜과 브러시로 되돌린다.
	//SelectObject(_dc, hOriginPen);
	//SelectObject(_dc, hOriginBrush);

	/*if (m_pAtlas == nullptr)
	{
		Rectangle(_dc
			, (int)(vPos.x)
			, (int)(vPos.y)
			, (int)(vPos.x + TILE_SIZE)
			, (int)(vPos.y + TILE_SIZE));
	}*/

	if (m_pAtlas != nullptr)
	{
		TransparentBlt(_dc
			, (int)vPos.x
			, (int)vPos.y
			, TILE_SIZE, TILE_SIZE
			, m_pAtlas->GetDC()
			, (int)m_vTextureStartPos.x
			, (int)m_vTextureStartPos.y
			, int(TILE_SIZE)
			, int(TILE_SIZE)
			, RGB(255, 0, 255));	 
	}

	CObj::render(_dc);




}

void CFrontTile::BeginOverlap(CCollider* _pOther)
{
	
}

void CFrontTile::OnOverlap(CCollider* _pOther)
{
	m_pAtlas = m_pOnGrassTex;
}

void CFrontTile::EndOverlap(CCollider* _pOther)
{
	GetAnimator()->Play(L"Grass_Stepped_Animation", false);
	m_pAtlas = m_pMagentaTex;
}

void CFrontTile::Save(FILE* _pFile)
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

	}

	fwrite(&m_bColliderUse, sizeof(bool), 1, _pFile);

	if (m_bColliderUse)
	{
		int ColliderType = int(GetCollider()->GetColliderType());
		fwrite(&ColliderType, sizeof(int), 1, _pFile);
	}
}

void CFrontTile::Load(FILE* _pFile)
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
	}

	fread(&m_bColliderUse, sizeof(bool), 1, _pFile);

	if (m_bColliderUse)
	{
		CreateCollider();
		//GetCollider()->SetScale(Vec2((float)TILE_SIZE - 1.1f, (float)TILE_SIZE - 1.1f));
		GetCollider()->SetScale(Vec2((float)TILE_SIZE - 6.f, (float)TILE_SIZE - 6.f));
		GetCollider()->SetOffsetPos(Vec2((float)TILE_SIZE / 2 + 0.5f, (float)TILE_SIZE / 2 + 0.5f));
	}

	if (m_bColliderUse)
	{
		int ColliderType;
		fread(&ColliderType, sizeof(int), 1, _pFile);
		GetCollider()->SetColliderType(COLLIDER_TYPE(ColliderType));

		if (GetCollider()->GetColliderType() == COLLIDER_TYPE::GRASS_FRONT)
		{
			SetAtlas(CResMgr::GetInst()->FindTexture(L"Magenta_Tile"));
			SetTextureStartPos(Vec2(0.f, 0.f));
			CreateAnimator();

			CResMgr::GetInst()->LoadTexture(L"Grass_Animation_Tex", L"texture\\Grass_Animation.bmp");
			CTexture* AnimationSet = CResMgr::GetInst()->FindTexture(L"Grass_Animation_Tex");
			GetAnimator()->CreateAnimation(L"Grass_Stepped_Animation", AnimationSet, Vec2(0.f, 0.f), Vec2(64.f, 64.f), Vec2(32.f, 32.f), 5, 0.1f);



		}

		 
	}

	
}


 

