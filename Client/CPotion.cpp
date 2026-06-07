#include "pch.h"
#include "CPotion.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CStartLevel.h"
#include "CLevelMgr.h"
#include "CPokemon.h"
#include "CEventMgr.h"

CPotion::CPotion() 
{
	SetName(L"potion");
	m_pInventoryTexture = CResMgr::GetInst()->FindTexture(L"Inventory_HP_Potion");
	m_pInventoryDesTex = CResMgr::GetInst()->FindTexture(L"HP_Potion_Descibe");
	m_iprice = 600;
	m_wprice = L"600";
	m_eBagType = BAG_TAB::ITEMS;
}

CPotion::~CPotion()
{
}

void CPotion::ItemUse()
{
	
	CStartLevel* pCurlev = dynamic_cast<CStartLevel*>(CLevelMgr::GetInst()->GetCurLevel());
	
	if (pCurlev->GetCurrentDetailGameState() == GAME_STATE_DETAIL::BATTLE_MAIN)
	{

		CPokemon* MainPokemon = pCurlev->GetMyPokemonBattle();

		MainPokemon->SetCurrentHP(MainPokemon->GetCurrentHP() + 50);

		if (MainPokemon->GetCurrentHP() > MainPokemon->GetHPMax())
			MainPokemon->SetCurrentHP(MainPokemon->GetHPMax());

		tEvent NextGameState;
		NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
		NextGameState.wParam = (DWORD_PTR)pCurlev;
		NextGameState.lParam = (DWORD_PTR)GAME_STATE::BATTLE;
		CEventMgr::GetInst()->AddEvent(NextGameState);


	}


	
}
