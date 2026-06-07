#include "pch.h"
#include "CSkill_Select.h"
#include "CStartLevel.h"
#include "CPokemon.h"
#include "CTexture.h"
#include "CResMgr.h"
#include "CKeyMgr.h"
#include "CSkills.h"
#include "CEventMgr.h"
#include <stdlib.h>
#include "CSound.h"
#include "CSoundMgr.h"

CSkill_Select::CSkill_Select()
{
	m_pMyPokemon = GetStartLevel()->GetMyPokemonBattle();
	m_pEnemyPokemon = GetStartLevel()->GetEnemyPokemonBattle();

	AddInitialArrow(Vec2(34.f, 47.f));
	AddArrow(Vec2(311.f, 47.f));
	AddArrow(Vec2(35.f, 107.f));
	AddArrow(Vec2(311.f, 107.f));
	
	 
}

CSkill_Select::~CSkill_Select()
{
}

void CSkill_Select::tick()
{
	if (GetStartLevel()->GetCurrentDetailGameState() == GAME_STATE_DETAIL::PLAYER_ATTACK)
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
			//(m_vpEntity[m_iIndex]->*m_vpDelegateFunc[m_iIndex])();
			//FindSkill();
			if (!(GetStartLevel()->IsPlayerAttackPrinted()))
			{
				GetStartLevel()->MakePlayerAttackPrinted();
				GetStartLevel()->AttackTextPrint(m_iIndex);

				CSound* pSound = CResMgr::GetInst()->FindSound(L"Tackle_BGM");
				pSound->SetPosition(0);
				pSound->SetVolume(100);
				pSound->Play(false);
			}
			

		}

	}
}

void CSkill_Select::FindSkill()
{
	if (GetStartLevel()->GetCurrentDetailGameState() == GAME_STATE_DETAIL::PLAYER_ATTACK)
	{
		wstring SkillName = m_pMyPokemon->GetSkillSet()[m_iIndex].s_Name;
		

		CSkills* SkillSet = CSkills::GetInst();
		map<wstring, bool(CSkills::*)(CPokemon*, CPokemon*)> Map = SkillSet->GetSkillMap();
		SkillSet->SetAttacker(m_pMyPokemon);
		SkillSet->SetDefender(m_pEnemyPokemon);
		bool (CSkills:: * p)(CPokemon*, CPokemon*) = SkillSet->GetSkillMap().find(SkillName)->second;
		bool IsDead = (SkillSet->*(Map.find(SkillName)->second))(m_pMyPokemon, m_pEnemyPokemon);
		
		if (m_pEnemyPokemon->GetCurrentHP() > 0)
		{
			tEvent NextGameStateDetail;
			NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
			NextGameStateDetail.wParam = (DWORD_PTR)GetStartLevel();
			NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::MONSTER_ATTACK;
			CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

			CSkill_Select* Hud = new CSkill_Select;
			Instantiate(Hud, Vec2(0.f, 0.f), LAYER::HUD);
		}

		else
		{
			tEvent NextGameStateDetail;
			NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
			NextGameStateDetail.wParam = (DWORD_PTR)GetStartLevel();
			NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::ENEMY_DEAD;
			CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

			CSkill_Select* Hud = new CSkill_Select;
			Instantiate(Hud, Vec2(0.f, 0.f), LAYER::HUD);

		}	

		GetStartLevel()->SetPlayerAttackPrinted(false);
		SetDead();
	}

	else if (GetStartLevel()->GetCurrentDetailGameState() == GAME_STATE_DETAIL::MONSTER_ATTACK)
	{
		//int RanNum = rand() % 4;


		//wstring SkillName = m_pEnemyPokemon->GetSkillSet()[RanNum].s_Name;


		//CSkills* SkillSet = CSkills::GetInst();
		//map<wstring, bool(CSkills::*)(CPokemon*, CPokemon*)> Map = SkillSet->GetSkillMap();
		//SkillSet->SetAttacker(m_pEnemyPokemon);
		//SkillSet->SetDefender(m_pMyPokemon);
		//bool (CSkills:: * p)(CPokemon*, CPokemon*) = SkillSet->GetSkillMap().find(SkillName)->second;
		//bool IsDead = (SkillSet->*(Map.find(SkillName)->second))(m_pEnemyPokemon, m_pMyPokemon);

		//if (m_pMyPokemon->GetCurrentHP() > 0)
		//{
		//	tEvent NextGameStateDetail;
		//	NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
		//	NextGameStateDetail.wParam = (DWORD_PTR)GetStartLevel();
		//	NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::PLAYER_ATTACK;
		//	CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

		//	CSkill_Select* Hud = new CSkill_Select;
		//	Instantiate(Hud, Vec2(0.f, 0.f), LAYER::HUD);
		//}

		//// 수정필요
		//else
		//{
		//	tEvent NextGameStateDetail;
		//	NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
		//	NextGameStateDetail.wParam = (DWORD_PTR)GetStartLevel();
		//	NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::ENEMY_DEAD;
		//	CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

		//	CSkill_Select* Hud = new CSkill_Select;
		//	Instantiate(Hud, Vec2(0.f, 0.f), LAYER::HUD);

		//}


	}

}


void CSkill_Select::render(HDC _dc)
{
	if (GetStartLevel()->GetCurrentDetailGameState() == GAME_STATE_DETAIL::PLAYER_ATTACK)
	{
		CTexture* pPanelTex = CResMgr::GetInst()->FindTexture(L"Battle_Skill_Panel");

		BitBlt(_dc, 0, 640 - pPanelTex->Height(), pPanelTex->Width(), pPanelTex->Height(), pPanelTex->GetDC(), 0, 0, SRCCOPY);

		BitBlt(_dc, int(0 + m_vArrowPos[m_iIndex].x), int(640 - pPanelTex->Height() + m_vArrowPos[m_iIndex].y), m_pArrowTexture->Width(), m_pArrowTexture->Height()
			, m_pArrowTexture->GetDC(), 0, 0, SRCCOPY);


		GetStartLevel()->SetFont(GetStartLevel()->GetTextFont());
		CustomItoA2(_dc, Vec2(807.f, 39.f), m_pMyPokemon->GetSkillSet()[m_iIndex].s_CurPP, 0, 640 - pPanelTex->Height());
		CustomItoA2(_dc, Vec2(880.f, 39.f), m_pMyPokemon->GetSkillSet()[m_iIndex].s_MaxPP, 0, 640 - pPanelTex->Height());

		GetStartLevel()->SetFont(GetStartLevel()->GetInventoryFont());
	}

	


}

 

