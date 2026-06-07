#include "pch.h"
#include "CCamerupt.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"

CCamerupt::CCamerupt()
{
	m_pBattleTexture = CResMgr::GetInst()->FindTexture(L"Camerupt_Normal");
	SetName(L"CAMERUPT");
}

CCamerupt::~CCamerupt()
{
}

void CCamerupt::tick()
{
	CPokemon::tick();
}

void CCamerupt::render(HDC _dc)
{
	CPokemon::render(_dc);

}


