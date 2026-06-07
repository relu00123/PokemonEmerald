#include "pch.h"
#include "CNPC.h"
#include "CTexture.h"
#include "CCollider.h"
#include "CResMgr.h"

CNPC::CNPC()
	: m_pTexture(nullptr)
	, m_eNPCType(NPC_TYPE::NONE)
{
	CreateCollider();


	if (m_eNPCType == NPC_TYPE::CASHIER)
	{
		GetCollider()->SetScale(Vec2((UINT)TILE_SIZE * 2, (UINT)TILE_SIZE));
	}

	else
	{
		GetCollider()->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
	}
	
}

CNPC::~CNPC()
{
}

void CNPC::tick()
{
	CObj::tick();
}

void CNPC::render(HDC _dc)
{
	Vec2 vPos = CCamera::GetInst()->GetRenderPos(GetPos());

	TransparentBlt(_dc
		, int(vPos.x - TILE_SIZE / 2.f)
		, int(vPos.y - (TILE_SIZE / 2.f + (m_pTexture->Height() - TILE_SIZE)))
		, int(m_pTexture->Width())
		, int(m_pTexture->Height())
		, m_pTexture->GetDC()
		, int(0.f)
		, int(0.f)
		, int(m_pTexture->Width())
		, int(m_pTexture->Height())
		, RGB(255, 0, 255));

	CObj::render(_dc);
}

void CNPC::BeginOverlap(CCollider* _pOther)
{
}

void CNPC::OnOverlap(CCollider* _pOther)
{
}

void CNPC::EndOverlap(CCollider* _pOther)
{
}

void CNPC::Save(FILE* _pFile)
{
	Vec2 vPos = GetPos();
	fwrite(&vPos, sizeof(Vec2), 1, _pFile);

	wstring strKey = m_pTexture->GetKey();
	SaveWString(strKey, _pFile);

	// 상대경로 저장
	wstring strRelativePath = m_pTexture->GetRelativePath();
	SaveWString(strRelativePath, _pFile);

	int TileType = (int)m_eNPCType;
	fwrite(&TileType, sizeof(int), 1, _pFile);

	int ColliderType = (int)m_eColliderType;
	fwrite(&ColliderType, sizeof(int), 1, _pFile);
}


void CNPC::Load(FILE* _pFile)
{
	Vec2 vPos;
	fread(&vPos, sizeof(Vec2), 1, _pFile);
	SetPos(vPos);

	// 키값, 상대경로 불러오기
	wstring strKey, strRelativePath;
	LoadWString(strKey, _pFile);
	LoadWString(strRelativePath, _pFile);
	m_pTexture = CResMgr::GetInst()->LoadTexture(strKey, strRelativePath);

	SetScale(Vec2(m_pTexture->Width(), m_pTexture->Height()));

	int NPCType;
	fread(&NPCType, sizeof(int), 1, _pFile);
	m_eNPCType = (NPC_TYPE)NPCType;

	int NPCColliderType;
	fread(&NPCColliderType, sizeof(int), 1, _pFile);
	m_eColliderType = (COLLIDER_TYPE)NPCColliderType;

	GetCollider()->SetColliderType(m_eColliderType);
}
 








 
