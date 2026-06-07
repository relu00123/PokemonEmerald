#include "pch.h"
#include "CMonsterBall.h"
#include "CResMgr.h"
#include "CTexture.h"

CMonsterBall::CMonsterBall()
{
	SetName(L"monsterball");
	m_pInventoryTexture = CResMgr::GetInst()->FindTexture(L"Inventory_Monster_Ball");
	m_pInventoryDesTex = CResMgr::GetInst()->FindTexture(L"Monster_Ball_Describe");
	m_iprice = 200;
	m_wprice = L"200";
	m_eBagType = BAG_TAB::POKEBALLS;
}

CMonsterBall::~CMonsterBall()
{
}