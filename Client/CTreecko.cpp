#include "pch.h"
#include "CTreecko.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"

CTreecko::CTreecko()
{
	//m_pBattleTexture = CResMgr::GetInst()->FindTexture(L"Treecko_Normal");
	m_pBattleTextureMine = CResMgr::GetInst()->FindTexture(L"Treecko_Normal_Mine");
	SetName(L"TREECKO");
}

CTreecko::~CTreecko()
{
}

void CTreecko::tick()
{
	CPokemon::tick();
}

void CTreecko::render(HDC _dc)
{
	CPokemon::render(_dc);

}