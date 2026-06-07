#include "pch.h"
#include "CWailord.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"

CWailord::CWailord()
{
	m_pBattleTexture = CResMgr::GetInst()->FindTexture(L"Wailord_Normal");
	SetName(L"WAILORD");
}

CWailord::~CWailord()
{
}

void CWailord::tick()
{
	CPokemon::tick();
}

void CWailord::render(HDC _dc)
{
	CPokemon::render(_dc);

}



