#include "pch.h"
#include "CStore.h"
#include "CLevel.h"
#include "CStartLevel.h"
#include "CKeyMgr.h"
#include "CText.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CEventMgr.h"
#include "CPotion.h"
#include "CMonsterBall.h"
#include "CStartLevel.h"
#include "CLevelMgr.h"
#include "CInventory.h"
#include "CCharacter.h"
#include "CSuperBall.h"
//#include "CHUD.h"

CStore::CStore():
	m_eStep(Buy_Step::Choose_Sell_Buy)
{
	m_aItem[0] = new CMonsterBall;
	m_aItem[1] = new CPotion;
	m_aItem[2] = new CSuperBall;

	AddInitialArrow(Vec2(55.f, 35.f));
	AddArrow(Vec2(55.f, 100.f));
	AddArrow(Vec2(55.f, 160.f));

	// delegate function 추가하는것부터 시작해야 함  
	AddDelegateFunc(this, (DELEGATE_HUD)&CStore::ToItemBuy);
	AddDelegateFunc(this, (DELEGATE_HUD)&CHUD::DoNothing);
	AddDelegateFunc(this, (DELEGATE_HUD)&CHUD::EndMenu);

	m_pBuyHUD = new CHUD;
	m_pBuyHUD->SetTexture(CResMgr::GetInst()->FindTexture(L"Store_Buy_List"));
	m_pBuyHUD->AddInitialArrow(Vec2(445.f, 70.f));
	m_pBuyHUD->AddArrow(Vec2(445.f, 135.f));
	m_pBuyHUD->AddArrow(Vec2(445.f, 195.f));

	m_pBuyHUD->AddDelegateFunc(this, (DELEGATE_HUD)&CStore::DetailToStoreSelectItem);
	m_pBuyHUD->AddDelegateFunc(this, (DELEGATE_HUD)&CStore::DetailToStoreSelectItem);
	m_pBuyHUD->AddDelegateFunc(this, (DELEGATE_HUD)&CStore::DetailToStoreSelectItem);

	
	m_pCheckHUD = new CHUD;
	m_pCheckHUD->SetTexture(CResMgr::GetInst()->FindTexture(L"YES_NO"));
	m_pCheckHUD->AddInitialArrow(Vec2(670.f, 330.f));
	m_pCheckHUD->AddArrow(Vec2(670.f, 390.f));

	m_pCheckHUD->AddDelegateFunc(this, (DELEGATE_HUD)&CStore::BuyItem);
	m_pCheckHUD->AddDelegateFunc(this, (DELEGATE_HUD)&CStore::ToItemBuy);

	

}

CStore::~CStore()
{
	delete m_pBuyHUD;
	delete m_pCheckHUD;

	for (int i = 0; i < 3; ++i)
	{
		delete m_aItem[i];
	}
}

void CStore::tick()
{
	GAME_STATE CurrentState = GetStartLevel()->GetCurrentGameState();

	switch (CurrentState)
	{
	case GAME_STATE::STORE:
	{
		if (IsTap(KEY::DOWN))
		{
			PlusIndex();
		}

		else if (IsTap(KEY::UP))
		{
			MinusIndex();
		}

		else if (IsTap(KEY::C))
		{
			(m_vpEntity[m_iIndex]->*m_vpDelegateFunc[m_iIndex])();
		}
	}
		break;
	case GAME_STATE::STORE_BUY:
	{
		

		if (IsTap(KEY::DOWN))
		{
			m_pBuyHUD->PlusIndex();
		}

		else if (IsTap(KEY::UP))
		{
			m_pBuyHUD->MinusIndex();
		}

		else if (IsTap(KEY::C) && GetStartLevel()->GetLayer(LAYER::TEXT).size() == 0)
		{
			int wantindex = m_pBuyHUD->GetIndex();
			(m_pBuyHUD->GetEntity()[m_pBuyHUD->GetIndex()]->*m_pBuyHUD->GetDelegateFunc()[m_pBuyHUD->GetIndex()])();


		}

		else if (IsTap(KEY::X))
		{
			// 구매 감사 Text 출력
			CText* pNewText = new CText;
			vector<wstring> m_vVariable;

			pNewText->init(L"text\\Buy5.txt", m_vVariable);
			pNewText->SetChooseGameState(true);
			pNewText->SetWantGameState(GAME_STATE::GAME_PLAY);
			Instantiate(pNewText, Vec2(5.f, 480.f), LAYER::TEXT);
			
		}
	}
		break;
	case GAME_STATE::STORE_BUY_QUANTITY:
	{

		

		if (IsTap(KEY::DOWN))
		{
			m_iQuantity -= 1; if (m_iQuantity < 0) m_iQuantity = 0;
		}

		else if (IsTap(KEY::UP))
		{
			m_iQuantity += 1;
		}

		

		else if (IsTap(KEY::C) && GetStartLevel()->GetLayer(LAYER::TEXT).size() == 0 && m_iQuantity != 0)
		{
			CText* pNewText = new CText;
			vector<wstring> m_vVariable;

			wstring ItemName = m_aItem[m_pBuyHUD->GetIndex()]->GetName();
			wstring Quantity = std::to_wstring(m_iQuantity);
			wstring Cost = std::to_wstring(m_iQuantity * m_aItem[m_pBuyHUD->GetIndex()]->Getprice());
			wstring ItemPrice = m_aItem[m_pBuyHUD->GetIndex()]->GetWprice();

			m_vVariable.push_back(ItemName);
			m_vVariable.push_back(Quantity);
			m_vVariable.push_back(Cost);

			pNewText->init(L"text\\Buy2.txt", m_vVariable);
			pNewText->SetChooseGameState(true);
			pNewText->SetWantGameState(GAME_STATE::ITEM_BUY_FINAL_CHECK);
			Instantiate(pNewText, Vec2(5.f, 480.f), LAYER::TEXT);

			
			ToItemBuyFinalCheck();
		}	
	}
	break;
	case GAME_STATE::ITEM_BUY_FINAL_CHECK:
	{
		if (IsTap(KEY::DOWN))
		{
			m_pCheckHUD->PlusIndex();
		}

		else if (IsTap(KEY::UP))
		{
			m_pCheckHUD->MinusIndex();
		}

		else if (IsTap(KEY::C) && GetStartLevel()->GetLayer(LAYER::TEXT).size() == 0)
		{
			(m_pCheckHUD->GetEntity()[m_pCheckHUD->GetIndex()]->*m_pCheckHUD->GetDelegateFunc()[m_pCheckHUD->GetIndex()])();
		}

	}
	break;
	default:
		break;
	}
}



void CStore::render(HDC _dc)
{
	GAME_STATE CurrentState = GetStartLevel()->GetCurrentGameState();

	switch (CurrentState)
	{
	case GAME_STATE::STORE:
	{
		// 무엇을 할 것인지 창을 띄운다.
		if (m_eStep == Buy_Step::Choose_Sell_Buy)
		{
			CTexture* Tex = CResMgr::GetInst()->FindTexture(L"Store_Talk_Panel");
			TransparentBlt(_dc, 30, 0, Tex->Width(), Tex->Height(), Tex->GetDC(), 0, 0, Tex->Width(), Tex->Height(), RGB(255, 0, 255));

			CTexture* pArrow = GetArrowTexture();
			vector<Vec2> pVecArrow = GetArrow();
			BitBlt(_dc, (int)pVecArrow[GetIndex()].x, (int)pVecArrow[GetIndex()].y, pArrow->Width(), pArrow->Height(), pArrow->GetDC(), 0, 0, SRCCOPY);
		}
	}
	break;
	
	case GAME_STATE::STORE_BUY_QUANTITY:
	{
		CTexture* pPanel = CResMgr::GetInst()->FindTexture(L"Buy_Count_Panel");
		TransparentBlt(_dc, 4, 150, pPanel->Width(), pPanel->Height(), pPanel->GetDC(), 0, 0, pPanel->Width(), pPanel->Height(), RGB(255, 0, 255));
		CustomItoA2(_dc, Vec2(0.f, 0.f), m_iQuantity, 170, 190);

	}
	case GAME_STATE::STORE_BUY:
	{
		// 아이템 목록 Panel 출력
		CTexture* Tex = CResMgr::GetInst()->FindTexture(L"Store_Buy_List");
		TransparentBlt(_dc, 0, 0, Tex->Width(), Tex->Height(), Tex->GetDC(), 0, 0, Tex->Width(), Tex->Height(), RGB(255, 0, 255));

		// 화살표 출력
		CTexture* pArrow = CResMgr::GetInst()->FindTexture(L"Arrow_Magenta");
		vector<Vec2> pVecArrow = m_pBuyHUD->GetArrow();
		TransparentBlt(_dc, (int)pVecArrow[m_pBuyHUD->GetIndex()].x, (int)pVecArrow[m_pBuyHUD->GetIndex()].y,
			pArrow->Width(), pArrow->Height(), pArrow->GetDC(), 0, 0, pArrow->Width(), pArrow->Height(), RGB(255, 0, 255));

		// 아이템 사진 출력
		CTexture* pItemTex = m_aItem[m_pBuyHUD->GetIndex()]->GetInventoryTexture();
		TransparentBlt(_dc, 20, 284, pItemTex->Width(), pItemTex->Height(), pItemTex->GetDC(),
			0, 0, pItemTex->Width(), pItemTex->Height(), RGB(255, 0, 255));

		// 아이템 설명 출력
		CTexture* pItemDesTex = m_aItem[m_pBuyHUD->GetIndex()]->GetInventoryDesTex();
		TransparentBlt(_dc, 8, 413, pItemDesTex->Width(), pItemDesTex->Height(), pItemDesTex->GetDC(),
			0, 0, pItemDesTex->Width(), pItemDesTex->Height(), RGB(255, 0, 255));

		// May 돈 출력
		int Money = GetStartLevel()->GetMainCharacter()->GetMoney();
		CustomItoA(_dc, 0, Money, 125, 27);
	}
	break;

	case GAME_STATE::STORE_ITEM_GIVING:
	case GAME_STATE::ITEM_BUY_FINAL_CHECK:
	{
		// 아이템 목록 Panel 출력
		CTexture* Tex = CResMgr::GetInst()->FindTexture(L"Store_Buy_List");
		TransparentBlt(_dc, 0, 0, Tex->Width(), Tex->Height(), Tex->GetDC(), 0, 0, Tex->Width(), Tex->Height(), RGB(255, 0, 255));

		// 화살표 출력
		CTexture* pArrow = CResMgr::GetInst()->FindTexture(L"Arrow_Magenta");
		vector<Vec2> pVecArrow = m_pBuyHUD->GetArrow();
		TransparentBlt(_dc, (int)pVecArrow[m_pBuyHUD->GetIndex()].x, (int)pVecArrow[m_pBuyHUD->GetIndex()].y,
			pArrow->Width(), pArrow->Height(), pArrow->GetDC(), 0, 0, pArrow->Width(), pArrow->Height(), RGB(255, 0, 255));

		// 아이템 사진 출력
		CTexture* pItemTex = m_aItem[m_pBuyHUD->GetIndex()]->GetInventoryTexture();
		TransparentBlt(_dc, 20, 284, pItemTex->Width(), pItemTex->Height(), pItemTex->GetDC(),
			0, 0, pItemTex->Width(), pItemTex->Height(), RGB(255, 0, 255));

		// 아이템 설명 출력
		CTexture* pItemDesTex = m_aItem[m_pBuyHUD->GetIndex()]->GetInventoryDesTex();
		TransparentBlt(_dc, 8, 413, pItemDesTex->Width(), pItemDesTex->Height(), pItemDesTex->GetDC(),
			0, 0, pItemDesTex->Width(), pItemDesTex->Height(), RGB(255, 0, 255));

		// May 돈 출력
		int Money = GetStartLevel()->GetMainCharacter()->GetMoney();
		CustomItoA(_dc, 0, Money, 125, 27);

		// YES_NO 출력
		CTexture* pCheckPanel = CResMgr::GetInst()->FindTexture(L"YES_NO");
		TransparentBlt(_dc, 640, 295, pCheckPanel->Width(), pCheckPanel->Height(), pCheckPanel->GetDC(), 0, 0, pCheckPanel->Width(), pCheckPanel->Height(), RGB(255, 0, 255));

		// 화살표 출력
		CTexture* pArrow_Check = CResMgr::GetInst()->FindTexture(L"Arrow_Magenta");
		vector<Vec2> pVecArrow_Check = m_pCheckHUD->GetArrow();
		TransparentBlt(_dc, (int)pVecArrow_Check[m_pCheckHUD->GetIndex()].x, (int)pVecArrow_Check[m_pCheckHUD->GetIndex()].y,
			pArrow_Check->Width(), pArrow_Check->Height(), pArrow_Check->GetDC(), 0, 0, pArrow_Check->Width(), pArrow_Check->Height(), RGB(255, 0, 255));

	}
	break;
	
	default:
		break;
	}

	if (GAME_STATE_DETAIL::STORE_SELECT_ITEM == GetStartLevel()->GetCurrentDetailGameState())
	{
		ClickItem(m_pBuyHUD->GetIndex());

		CStartLevel* pStartLevel = GetStartLevel();
		tEvent NextGameStateDetail;
		NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
		NextGameStateDetail.wParam = (DWORD_PTR)pStartLevel;
		NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::NONE;
		CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

		
	}
}

void CStore::ToItemBuy()
{
	CStartLevel* pStartLevel = GetStartLevel();
	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)pStartLevel;
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::STORE_BUY;
	CEventMgr::GetInst()->AddEvent(NextGameState);

	m_iQuantity = 0;

}

	 

void CStore::ToItemBuyFinalCheck()
{
	CStartLevel* pStartLevel = GetStartLevel();
	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)pStartLevel;
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::ITEM_BUY_FINAL_CHECK;
	CEventMgr::GetInst()->AddEvent(NextGameState);
}

void CStore::DetailToStoreSelectItem()
{
	CStartLevel* pStartLevel = GetStartLevel();
	tEvent NextGameStateDetail;
	NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
	NextGameStateDetail.wParam = (DWORD_PTR)pStartLevel;
	NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::STORE_SELECT_ITEM;
	CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

	
	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)pStartLevel;
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::STORE_BUY_QUANTITY;
	CEventMgr::GetInst()->AddEvent(NextGameState);

}

void CStore::ClickItem(int _Index)
{
	CText* pNewText = new CText;
	vector<wstring> m_vVariable;
	
	wstring ItemName   = m_aItem[m_pBuyHUD->GetIndex()]->GetName();
	wstring ItemPrice = m_aItem[m_pBuyHUD->GetIndex()]->GetWprice();

	m_vVariable.push_back(ItemName);
	m_vVariable.push_back(ItemPrice);
	
	pNewText->init(L"text\\Buy1.txt", m_vVariable);
	pNewText->SetChooseGameState(true);
	pNewText->SetWantGameState(GAME_STATE::STORE_BUY_QUANTITY);
	Instantiate(pNewText, Vec2(5.f, 480.f), LAYER::TEXT);
}

void CStore::BuyItem(int _Index)
{
	// 돈이 충분한 경우
	if (GetStartLevel()->GetMainCharacter()->GetMoney() >= m_iQuantity * m_aItem[m_pBuyHUD->GetIndex()]->Getprice())
	{
		CItem* Item = m_aItem[m_pBuyHUD->GetIndex()]->Clone();

		// 돈 차감
		GetStartLevel()->GetMainCharacter()->SetMoney(GetStartLevel()->GetMainCharacter()->GetMoney() - m_iQuantity * Item->Getprice());

		// 가방에 아이템 추가
		GetStartLevel()->GetCharInventory()->AddItem_BallTap(Item->GetBagType(), Item, m_iQuantity);

		// 구매 감사 Text 출력
		CText* pNewText = new CText;
		vector<wstring> m_vVariable;

		pNewText->init(L"text\\Buy3.txt", m_vVariable);
		pNewText->SetChooseGameState(true);
		pNewText->SetWantGameState(GAME_STATE::STORE_BUY);
		Instantiate(pNewText, Vec2(5.f, 480.f), LAYER::TEXT);
	}

	// 돈이 충분하지 않은 경우
	else
	{
		// 구매 불가 Text 출력
		CText* pNewText = new CText;
		vector<wstring> m_vVariable;

		pNewText->init(L"text\\Buy4.txt", m_vVariable);
		pNewText->SetChooseGameState(true);
		pNewText->SetWantGameState(GAME_STATE::STORE_BUY);
		Instantiate(pNewText, Vec2(5.f, 480.f), LAYER::TEXT);
	}

	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)GetStartLevel();
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::STORE_ITEM_GIVING;
	CEventMgr::GetInst()->AddEvent(NextGameState);

	m_iQuantity = 0;
	 
}


