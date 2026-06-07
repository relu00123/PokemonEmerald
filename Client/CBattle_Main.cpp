#include "pch.h"
#include "CKeyMgr.h"
#include "CTexture.h"
#include "CResMgr.h"
#include "CBattle_Main.h"
#include "CText.h"
#include "CStartLevel.h"
#include "CLevelMgr.h"
#include "CEventMgr.h"
#include "CSkill_Select.h"

CBattle_Main::CBattle_Main()
{
	m_pTexture = CResMgr::GetInst()->LoadTexture(L"Battle_Main_HUD", L"texture\\Battle\\Battle_Main_HUD.bmp");
	m_pArrowTexture = CResMgr::GetInst()->FindTexture(L"Arrow_Magenta");
	AddInitialArrow(Vec2(510.f, 495.f));
	AddArrow(Vec2(735.f, 495.f));
	AddArrow(Vec2(510.f, 560.f));
	AddArrow(Vec2(735.f, 560.f));

	AddDelegateFunc(this, (DELEGATE_HUD)&CBattle_Main::ToFightHUD);
	AddDelegateFunc(this, (DELEGATE_HUD)&CBattle_Main::ToCharInventory);
	AddDelegateFunc(this, (DELEGATE_HUD)&CBattle_Main::ToPokemonInventory);
	AddDelegateFunc(this, (DELEGATE_HUD)&CBattle_Main::RunAway);

}

CBattle_Main::~CBattle_Main()
{
}

void CBattle_Main::RunAway()
{
	SetDead();

	CText* ptext = new CText;
	CTexture* pPanelTex = CResMgr::GetInst()->FindTexture(L"Battle_Text_Panel");
	vector<wstring> m_vVariable;
	ptext->SetPos(Vec2(0.f, 448.f));
	ptext->SetPanelTexture(pPanelTex);
	ptext->SetWantGameState(GAME_STATE::GAME_PLAY);
	ptext->init(L"text\\GotAwaySafely.txt", m_vVariable);
	ptext->SetMap(GetStartLevel()->GetTextFontWhite());
	ptext->SetCurrentPrintInitialPos(Vec2(56.f, 37.f));
	ptext->SetDelegateUse(true);
	ptext->SetEntity(GetStartLevel());
	ptext->SetDelegateFunc((DELEGATE_FUNC)&CStartLevel::RunAwayCleanUp);
	
	Instantiate(ptext, ptext->GetPos(), LAYER::TEXT);


}

void CBattle_Main::ToCharInventory()
{
	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)m_pStartLevel;
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::CHAR_INVENTORY;
	CEventMgr::GetInst()->AddEvent(NextGameState);
}

void CBattle_Main::ToPokemonInventory()
{
	CHUD::ToPokemonInventory();


	SetHUDState(HUD_STATE::POKEMON_INVENTORY);
	
	tEvent NextGameStateDetail;
	NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
	NextGameStateDetail.wParam = (DWORD_PTR)GetStartLevel();
	NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::NONE;
	CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

	GetStartLevel()->SetIsFromBattle(true);

	 


}

void CBattle_Main::ToFightHUD()
{
	tEvent NextGameStateDetail;
	NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
	NextGameStateDetail.wParam = (DWORD_PTR)GetStartLevel();
	NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::PLAYER_ATTACK;
	CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

	CSkill_Select* Hud = new CSkill_Select;
	Hud->SetName(L"Skill_Select");
	Instantiate(Hud, Vec2(0.f, 0.f), LAYER::HUD);

}

 

void CBattle_Main::tick()
{
	if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::BATTLE && GetStartLevel()->GetCurrentDetailGameState() == GAME_STATE_DETAIL::BATTLE_MAIN)
	{
		if (IsTap(KEY::RIGHT))
		{
			if (m_iIndex == 0)
			{
				m_iIndex = 1;
			}
			else if (m_iIndex == 2)
			{
				m_iIndex = 3;
			}
		}
		else if (IsTap(KEY::LEFT))
		{
			if (m_iIndex == 1)
			{
				m_iIndex = 0;
			}
			else if (m_iIndex == 3)
			{
				m_iIndex = 2;
			}
		}
		else if (IsTap(KEY::DOWN))
		{
			if (m_iIndex == 0)
			{
				m_iIndex = 2;
			}
			else if (m_iIndex == 1)
			{
				m_iIndex = 3;
			}
		}
		else if (IsTap(KEY::UP))
		{
			if (m_iIndex == 2)
			{
				m_iIndex = 0;
			}
			else if (m_iIndex == 3)
			{
				m_iIndex = 1;
			}

		}
		else if (IsTap(KEY::C))
		{
			(m_vpEntity[m_iIndex]->*m_vpDelegateFunc[m_iIndex])();

		}
	}

	
}

void CBattle_Main::render(HDC _dc)
{
	if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::BATTLE && GetStartLevel()->GetCurrentDetailGameState() == GAME_STATE_DETAIL::BATTLE_MAIN)
	{
		// Panel 출력
		BitBlt(_dc, 960 - m_pTexture->Width(), 640 - m_pTexture->Height(), m_pTexture->Width(), m_pTexture->Height(), m_pTexture->GetDC(), 0, 0, SRCCOPY);

		// 화살표 출력 
		TransparentBlt(_dc, (int)m_vArrowPos[m_iIndex].x, (int)m_vArrowPos[m_iIndex].y, m_pArrowTexture->Width(), m_pArrowTexture->Height(), m_pArrowTexture->GetDC(), 0, 0,
			m_pArrowTexture->Width(), m_pArrowTexture->Height(), RGB(255, 0, 255));

		// what will @ do 출력
	}
}



