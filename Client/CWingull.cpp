#include "pch.h"
#include "CWingull.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"

CWingull::CWingull()
{
	m_pBattleTexture = CResMgr::GetInst()->FindTexture(L"Wingull_Normal");
	m_pBattleTextureMine = CResMgr::GetInst()->FindTexture(L"Wingull_Normal_Mine");
	SetName(L"WINGULL");
}

CWingull::~CWingull()
{
}

void CWingull::tick()
{
	CPokemon::tick();
}

void CWingull::render(HDC _dc)
{
	CPokemon::render(_dc);
	
}




