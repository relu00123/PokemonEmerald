#include "pch.h"
#include "CSlaking.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"

CSlaking::CSlaking()
{
	//m_pBattleTexture = CResMgr::GetInst()->FindTexture(L"Treecko_Normal");
	m_pBattleTextureMine = CResMgr::GetInst()->FindTexture(L"Slaking_Normal_Mine");
	SetName(L"SLAKING");
}

CSlaking::~CSlaking()
{
}

void CSlaking::tick()
{
	CPokemon::tick();
}

void CSlaking::render(HDC _dc)
{
	CPokemon::render(_dc);

}