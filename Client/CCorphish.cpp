#include "pch.h"
#include "CCorphish.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"

CCorphish::CCorphish()
{
	//m_pBattleTexture = CResMgr::GetInst()->FindTexture(L"Treecko_Normal");
	m_pBattleTextureMine = CResMgr::GetInst()->FindTexture(L"Corphish_Normal_Mine");
	SetName(L"CORPHISH");
}

CCorphish::~CCorphish()
{
}

void CCorphish::tick()
{
	CPokemon::tick();
}

void CCorphish::render(HDC _dc)
{
	CPokemon::render(_dc);

}