#include "pch.h"
#include "CZangoose.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"

CZangoose::CZangoose()
{
	m_pBattleTexture = CResMgr::GetInst()->FindTexture(L"Zangoose_Normal");
	SetName(L"ZANGOOSE");
}

CZangoose::~CZangoose()
{
}

void CZangoose::tick()
{
	CPokemon::tick();
}

void CZangoose::render(HDC _dc)
{
	CPokemon::render(_dc);

}



