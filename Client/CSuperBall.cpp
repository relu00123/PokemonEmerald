#include "pch.h"
#include "CSuperBall.h"
#include "CResMgr.h"
#include "CTexture.h"

CSuperBall::CSuperBall()
{
	SetName(L"superball");
	m_pInventoryTexture = CResMgr::GetInst()->FindTexture(L"Inventory_Super_Ball");
	m_pInventoryDesTex = CResMgr::GetInst()->FindTexture(L"Super_Ball_Describe");
	m_iprice = 700;
	m_wprice = L"700";
	m_eBagType = BAG_TAB::POKEBALLS;
}

CSuperBall::~CSuperBall()
{
}