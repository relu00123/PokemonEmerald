#include "pch.h"
#include "CInventory.h"
#include "CTexture.h"
#include "CResMgr.h"
#include "CBagList.h"
#include "CKeyMgr.h"
#include "CStartLevel.h"
#include "CEventMgr.h"
#include "CItem.h"
#include "CPotion.h"
#include "CMonsterBall.h"

CInventory::CInventory()
{
	for (int i = 0; i < (UINT)BAG_TAB::END; ++i)
	{
		m_pBagList[i] = new CBagList;
	}

	/*CMonsterBall* Test2 = new CMonsterBall;
	m_pBagList[0]->AddItem(Test2, 3);*/
}

CInventory::~CInventory()
{	
	for (int i = 0; i < (UINT)BAG_TAB::END; ++i)
	{
		delete m_pBagList[i];
	}
}

void CInventory::tick()
{
	if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::CHAR_INVENTORY)
	{

		if (IsTap(KEY::RIGHT))
		{
			PlusIndexRotate();
		}

		else if (IsTap(KEY::LEFT))
		{
			MinusIndexRotate();
		}

		else if (IsTap(KEY::X))
		{
			ToMainMenu();
		}

		m_pBagList[GetIndex()]->tick(); 
	}
}

void CInventory::AddItem_BallTap(BAG_TAB _Tab, CItem* _Item, int _Count)
{
	m_pBagList[(UINT)_Tab]->AddItem(_Item, _Count);
}

void CInventory::ToMainMenu()
{
	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)GetStartLevel();
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::MENU;
	CEventMgr::GetInst()->AddEvent(NextGameState);
}

void CInventory::render(HDC _dc)
{
	if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::CHAR_INVENTORY)
	{
		// 현재 인덱스
		int CurIndex = GetIndex();

		// Inventory 출력
		CTexture* pInventoryTex = CResMgr::GetInst()->FindTexture(L"Inventory_Texture");
		BitBlt(_dc, 0, 0, pInventoryTex->Width(), pInventoryTex->Height(), pInventoryTex->GetDC(), 0, 0, SRCCOPY);

		// 메뉴 출력 
		wstring Tex[(UINT)BAG_TAB::END] = {
			L"Inventory_Items", L"Inventory_PokeBalls", L"Inventory_Berries", L"Inventory_KeyItems",  L"Inventory_TMs&HMs"};
		CTexture* CurHeadTex = CResMgr::GetInst()->FindTexture(Tex[CurIndex]);
		BitBlt(_dc, 93, 30, CurHeadTex->Width(), CurHeadTex->Height(), CurHeadTex->GetDC(), 0, 0, SRCCOPY);

		// 메뉴 밑의 점 출력
		CTexture* pSquare = CResMgr::GetInst()->FindTexture(L"Inventory_Current_Tab");
		Vec2 Pos[(UINT)BAG_TAB::END] = { Vec2(160.f, 97.f), Vec2(192.f, 97.f), Vec2(224.f, 97.f), Vec2(256.f, 97.f), Vec2(288.f, 97.f) };
		TransparentBlt(_dc, (int)Pos[CurIndex].x, (int)Pos[CurIndex].y,
			pSquare->Width(), pSquare->Height(), pSquare->GetDC(), 0, 0, pSquare->Width(), pSquare->Height(), RGB(255, 0, 255));

		 




		m_pBagList[GetIndex()]->render(_dc);
	}
}

 


