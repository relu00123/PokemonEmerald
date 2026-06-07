#include "pch.h"
#include "CIllumise.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"

CIllumise::CIllumise()
{
	//m_pBattleTexture = CResMgr::GetInst()->FindTexture(L"Treecko_Normal");
	m_pBattleTextureMine = CResMgr::GetInst()->FindTexture(L"Illumise_Normal_Mine");
	SetName(L"ILLUMISE");
}

CIllumise::~CIllumise()
{
}

void CIllumise::tick()
{
	CPokemon::tick();
}

void CIllumise::render(HDC _dc)
{
	CPokemon::render(_dc);

}