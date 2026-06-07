#include "pch.h"
#include "CMouse.h"
#include "CKeyMgr.h"
#include "CTexture.h"

CMouse::CMouse()
	: m_iXSize(0)
	, m_iYSize(0)
	, m_pTexture(nullptr)
	, m_vTextureStartPos{}
	, m_eTileType(TILE_TYPE::NONE)
{
}

CMouse::~CMouse()
{
}

void CMouse::tick()
{
}

void CMouse::render(HDC _dc)
{
	if (m_pTexture)
	{

		BitBlt(_dc 
			, int((MOUSE_POS - (TILE_SIZE/2.f)).x)
			, int((MOUSE_POS - (TILE_SIZE/2.f)).y)
			, TILE_SIZE, TILE_SIZE
			, m_pTexture->GetDC()
			, (int)m_vTextureStartPos.x
			, (int)m_vTextureStartPos.y
			, SRCCOPY);
	}
}
