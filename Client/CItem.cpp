#include "pch.h"
#include "CItem.h"
#include "CCollider.h"
#include "CTexture.h"

CItem::CItem()
	: m_pTexture(nullptr)
	, m_vTextureStrartPos{}
{
	CreateCollider();


	// 충돌체 설정
	GetCollider()->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
}

CItem::~CItem()
{
}

void CItem::ItemUse()
{
}

void CItem::tick()
{
	CObj::tick();
}

void CItem::render(HDC _dc)
{
	Vec2 vPos = CCamera::GetInst()->GetRenderPos(GetPos());

	TransparentBlt(_dc
		, int(vPos.x - TILE_SIZE / 2.f)
		, int(vPos.y - TILE_SIZE / 2.f)
		, int(TILE_SIZE)
		, int(TILE_SIZE)
		, m_pTexture->GetDC()
		, int(m_vTextureStrartPos.x)
		, int(m_vTextureStrartPos.y)
		, int(TILE_SIZE)
		, int(TILE_SIZE)
		, RGB(255, 0, 255));

	CObj::render(_dc);
}
