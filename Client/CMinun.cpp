#include "pch.h"
#include "CMinun.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"

CMinun::CMinun()
{
	//m_pBattleTexture = CResMgr::GetInst()->FindTexture(L"Treecko_Normal");
	m_pBattleTextureMine = CResMgr::GetInst()->FindTexture(L"Minun_Normal_Mine");
	SetName(L"MINUN");
}

CMinun::~CMinun()
{
}

void CMinun::tick()
{
	CPokemon::tick();
}

void CMinun::render(HDC _dc)
{
	CPokemon::render(_dc);

}