#include "pch.h"
#include "CStartLevel.h"
#include "CCamera.h"
#include "CEventMgr.h"
#include "CBackGround.h"
#include "CEngine.h"
#include "CResMgr.h"
#include "CPokemon.h"
#include "CCharacter.h"
#include "CTexture.h"
#include "CText.h"
#include "CBattle_Main.h"
#include "CCamera.h"
#include "CSkills.h"
#include "CSkill_Select.h"
#include <stdlib.h>
#include "CWingull.h"
#include "CCamerupt.h"
#include "CZangoose.h"
#include "CWailord.h"
#include <stdlib.h>
#include "CSound.h"
#include "CSoundMgr.h"
#include <time.h>

void CStartLevel::BattleTick()
{
	Vec2 MainCamPos = CCamera::GetInst()->GetLook();


	switch (m_eCurrentDetailGameState)
	{
	case GAME_STATE_DETAIL::BATTLE_ENCOUNTER:
	{
		// 포켓몬 조우시 카메라 효과 1 - 깜박거림
		if (!m_bCameraEffect1Used)
		{
			CSound* pSound = CResMgr::GetInst()->FindSound(L"Battle_BGM");
			pSound->SetPosition(0.5);
			pSound->PlayToBGM();

			CCamera::GetInst()->FadeOut(0.3f);
			CCamera::GetInst()->FadeIn(0.3f);
			CCamera::GetInst()->FadeOut(0.3f);
			CCamera::GetInst()->FadeIn(0.3f);
			CCamera::GetInst()->FadeOut(0.3f);
			CCamera::GetInst()->FadeIn(0.3f);
			m_bCameraEffect1Used = true;  
		}


		// 아직 카메라 효과가 끝나지 않았다면 카메라 위치를 변경시키지 않음 
		if (!CCamera::GetInst()->IsCamEffectListEmpty())
			return;


		bool a = m_bIsEnemyPanelPrinted;

		// Battle Scene으로 카메라 위치 변경 및 CameraEffec2 실행
		if (!m_bBattle_CameraMoved)
		{
			// 전투 씬에 필요한 BackGroud 생성
			CBackGround* Background = new CBackGround;
			Background->SetPos(Vec2(0.f, 0.f));
			Background->SetTexture(CResMgr::GetInst()->FindTexture(L"Battle_Ground"));
			Instantiate(Background, Vec2(Background->GetPos()), LAYER::BACKGROUND);

			// 전투 씬에 필요한 Enemy Ground 생성
			CBackGround* EnemyGround = new CBackGround;
			EnemyGround->SetPos(Vec2(-512.f, 180.f));
			EnemyGround->SetTexture(CResMgr::GetInst()->FindTexture(L"Back_Ground_Enemy"));
			EnemyGround->SetEndPos(Vec2(448.f, 180.f));
			EnemyGround->SetAttribute(BACKGROUND_ATTRIBUTE::MOVE_RIGHT);
			EnemyGround->SetSpeed(400.f);
			Instantiate(EnemyGround, Vec2(EnemyGround->GetPos()), LAYER::BACKGROUND);

			// 전투 씬에 필요한 My Ground 생성
			CBackGround* MyGround = new CBackGround;
			MyGround->SetPos(Vec2(960.f, 387.f));
			MyGround->SetTexture(CResMgr::GetInst()->FindTexture(L"Back_Ground_Mine"));
			MyGround->SetEndPos(Vec2(16.f, 387.f));
			MyGround->SetAttribute(BACKGROUND_ATTRIBUTE::MOVE_LEFT);
			MyGround->SetSpeed(400.f);
			Instantiate(MyGround, Vec2(MyGround->GetPos()), LAYER::BACKGROUND);


			int RanNum = rand() % 4;
			m_pEnemyPokemonBattle = m_pEnemyPokemonSet[RanNum];



			// 전투씬에 필요한 포켓몬 Render Positon 세팅
			m_pEnemyPokemonBattle->SetPos(Vec2(-352.f, 0.f));
			m_pEnemyPokemonBattle->SetRenderEndPos(Vec2(608.f, 0.f));
			m_pEnemyPokemonBattle->SetRenderSpeed(400.f);
			m_pEnemyPokemonBattle->SetRenderAttribute(Pokemon_Render_Atrribute::MOVER_RIGHT);

			m_pEnemyPokemonBattle->SetHealthBarPos(Vec2(-400.f, 50.f));
			m_pEnemyPokemonBattle->SetHealthBarEndPos(Vec2(70.f, 50.f));
			m_pEnemyPokemonBattle->SetHealthPanelTex(CResMgr::GetInst()->FindTexture(L"Battle_Enemy_Health_Panel"));

			//BattleItoA(m_pEnemyPokemonBattle->, Vec2(302.f, 20.f), m_pEnemyPokemonBattle->GetLevel(), 0, 0);

			// 전투씬에 필요한 케릭터 Render Postion 세팅
			m_pMainCharacter->SetPos(Vec2(1205.f, 239.f));
			m_pMainCharacter->SetRenderEndPos(Vec2(261.f, 239.f));
			m_pMainCharacter->SetRenderSpeed(400.f);
			m_pMainCharacter->SetBattleMoveAttribute(Battle_Move_Attribute::LEFT);


			// 전투씬 초반에 나올 풀
			CBackGround* Grass = new CBackGround;
			Grass->SetPos(Vec2(0.f, 262.f));
			Grass->SetTexture(CResMgr::GetInst()->FindTexture(L"Battle_Grass"));
			Grass->SetEndPos(Vec2(-2880.f, 262.f));
			Grass->SetAttribute(BACKGROUND_ATTRIBUTE::GRASS_MOVE);
			Grass->SetSpeed(400.f);
			Instantiate(Grass, Vec2(Grass->GetPos()), LAYER::OUTLAYER);

			// 카매라 가리게 상단 부분  
			CBackGround* UpperBlind = new CBackGround;
			UpperBlind->SetPos(Vec2(0.f, 0.f));
			UpperBlind->SetTexture(CResMgr::GetInst()->FindTexture(L"Battle_Blind"));
			UpperBlind->TimerUse(3);
			UpperBlind->SetAttribute(BACKGROUND_ATTRIBUTE::MOVE_UP);
			Instantiate(UpperBlind, Vec2(UpperBlind->GetPos()), LAYER::OUTLAYER);

			//카메라 가리게 하단부분  
			CBackGround* DownBlind = new CBackGround;
			DownBlind->SetPos(Vec2(0.f, 320.f));
			DownBlind->SetTexture(CResMgr::GetInst()->FindTexture(L"Battle_Blind"));
			DownBlind->TimerUse(3);
			DownBlind->SetAttribute(BACKGROUND_ATTRIBUTE::MOVE_DOWN);
			Instantiate(DownBlind, Vec2(DownBlind->GetPos()), LAYER::OUTLAYER);

			 
			m_vResetCamera = m_pMainCharacter->GetNextPos();

			CCamera::GetInst()->SetLook(Vec2(20000.f, 20000.f));
			m_bBattle_CameraMoved = true;
	
		}

		// Text 출력
		if (!m_bAppearedPrinted && m_bIsEnemyPanelPrinted)
		{
			// Text 출력 단, Enemy Health Panel이 끝까지 다 출력 된 후에 할 수 있다.
			CText* AppearText = new CText;
			CTexture* PanelTex = CResMgr::GetInst()->FindTexture(L"Battle_Text_Panel");
			vector<wstring> m_vVariable;
			m_vVariable.push_back(m_pEnemyPokemonBattle->GetName());
			m_vVariable.push_back(m_pMyPokemonBattle->GetName());  // 내 포켓몬으로 수정해야한다.
			AppearText->SetPos(Vec2(0.f, 448.f));
			AppearText->SetChooseGameState(true);
			AppearText->SetPanelTexture(PanelTex);
			AppearText->SetWantGameState(GAME_STATE::BATTLE);
			AppearText->init(L"text\\Appeared.txt", m_vVariable);
			AppearText->SetMap(GetTextFontWhite());
			AppearText->SetDelegateUse(true);
			AppearText->SetEntity(this);
			AppearText->SetCurrentPrintInitialPos(Vec2(56.f, 37.f));
			AppearText->SetDelegateFunc((DELEGATE_FUNC)&CStartLevel::MakeThrowAble);
			Instantiate(AppearText, AppearText->GetPos(), LAYER::TEXT);
			m_bAppearedPrinted = true;

		}

		// 포켓몬 던지기
		if (m_bAppearedPrinted && !m_bPokemonThrowed && m_bIsThrowAble)
		{
			m_pMainCharacter->SetRenderEndPos(Vec2(-600.f, 239.f));
			m_pMainCharacter->SetRenderSpeed(400.f);
			m_pMainCharacter->SetBattleMoveAttribute(Battle_Move_Attribute::THROW);
		}

		// 포켓몬 소환하기
		if (m_bPokemonSummonReady)
		{
			// 포켓몬 소환, 체력바 출력
		/*	m_pEnemyPokemonBattle->SetPos(Vec2(-352.f, 0.f));
			m_pEnemyPokemonBattle->SetRenderEndPos(Vec2(608.f, 0.f));
			m_pEnemyPokemonBattle->SetRenderSpeed(400.f);
			m_pEnemyPokemonBattle->SetRenderAttribute(Pokemon_Render_Atrribute::MOVER_RIGHT);

			m_pEnemyPokemonBattle->SetHealthBarPos(Vec2(-400.f, 50.f));
			m_pEnemyPokemonBattle->SetHealthBarEndPos(Vec2(70.f, 50.f));
			m_pEnemyPokemonBattle->SetHealthPanelTex(CResMgr::GetInst()->FindTexture(L"Battle_Enemy_Health_Panel"));*/

			m_pMyPokemonBattle->SetPos(Vec2(135.f, 217.f));
			m_pMyPokemonBattle->SetRenderAttribute(Pokemon_Render_Atrribute::SUMMON);

			m_pMyPokemonBattle->SetHealthBarPos(Vec2(970.f, 257.f));
			m_pMyPokemonBattle->SetHealthBarEndPos(Vec2(520.f, 257.f));
			m_pMyPokemonBattle->SetRenderSpeed(400.f);
			m_pMyPokemonBattle->SetHealthPanelTex(CResMgr::GetInst()->FindTexture(L"Battle_My_Health_Panel"));
			m_pMyPokemonBattle->SetEXPTex(CResMgr::GetInst()->FindTexture(L"Battle_Exp"));
	
			m_bPokemonSummonReady = false;
		}

		
		// Battle Main phase로 넘어감
		if (m_bBattle_EncounterFinished)
		{
			 m_bBattle_EncounterFinished= false;
			 m_bBattle_CameraMoved= false;
			 m_bCameraEffect1Used =false;
			 m_bIsEnemyPanelPrinted =false;
			 m_bAppearedPrinted = false;
			 m_bPokemonThrowed = false;
			 m_bIsThrowAble = false	;
			 m_bPokemonSummonReady = false;
			 m_bBattle_Main_HUD_Created = false;

			ToBattle_Main();
		}
	}

	
	break;

	case GAME_STATE_DETAIL::BATTLE_MAIN:
	{
		std::vector<CObj*> Debug = GetLayer(LAYER::HUD);
		

		//  Main HUD를 만든다
		if (!m_bBattle_Main_HUD_Created)
		{
			CBattle_Main* phud = new CBattle_Main;
			Instantiate(phud, Vec2(0.f, 0.f), LAYER::HUD);
			m_bBattle_Main_HUD_Created = true;
		}

		if (m_bPokemonSummonReady)
		{
			// 포켓몬 소환, 체력바 출력
		/*	m_pEnemyPokemonBattle->SetPos(Vec2(-352.f, 0.f));
			m_pEnemyPokemonBattle->SetRenderEndPos(Vec2(608.f, 0.f));
			m_pEnemyPokemonBattle->SetRenderSpeed(400.f);
			m_pEnemyPokemonBattle->SetRenderAttribute(Pokemon_Render_Atrribute::MOVER_RIGHT);

			m_pEnemyPokemonBattle->SetHealthBarPos(Vec2(-400.f, 50.f));
			m_pEnemyPokemonBattle->SetHealthBarEndPos(Vec2(70.f, 50.f));
			m_pEnemyPokemonBattle->SetHealthPanelTex(CResMgr::GetInst()->FindTexture(L"Battle_Enemy_Health_Panel"));*/

			m_pMyPokemonBattle->SetPos(Vec2(135.f, 217.f));
			m_pMyPokemonBattle->SetRenderAttribute(Pokemon_Render_Atrribute::SUMMON);

			m_pMyPokemonBattle->SetHealthBarPos(Vec2(970.f, 257.f));
			m_pMyPokemonBattle->SetHealthBarEndPos(Vec2(520.f, 257.f));
			m_pMyPokemonBattle->SetRenderSpeed(400.f);
			m_pMyPokemonBattle->SetHealthPanelTex(CResMgr::GetInst()->FindTexture(L"Battle_My_Health_Panel"));
			m_pMyPokemonBattle->SetEXPTex(CResMgr::GetInst()->FindTexture(L"Battle_Exp"));

			m_bPokemonSummonReady = false;
		}

		Vec2 test = m_pEnemyPokemonBattle->GetPos();
		m_pEnemyPokemonBattle->SetPos(Vec2(608.f, 0.f));

		


		int a = 0;
	}
	break;

	case GAME_STATE_DETAIL::PLAYER_ATTACK:
	{
		 

	}
	break;
	case GAME_STATE_DETAIL::MONSTER_ATTACK:
	{
		if (!m_bMonsterAttackPrinted)
			//srand((unsigned int)time(NULL));
		{
			int RandNum = rand() % 4;

			wstring SkillName = m_pEnemyPokemonBattle->GetSkillSet()[RandNum].s_Name;
			m_wMonsterSkillName = SkillName;

			// 상대방 포켓몬이 공격을 한다 Text출력
			CText* MonsterAttack = new CText;
			CTexture* PanelTex = CResMgr::GetInst()->FindTexture(L"Battle_Text_Panel");
			vector<wstring> m_vVariable;
			m_vVariable.push_back(m_pEnemyPokemonBattle->GetName());
			m_vVariable.push_back(SkillName);
			MonsterAttack->SetPos(Vec2(0.f, 448.f));
			MonsterAttack->SetChooseGameState(true);
			MonsterAttack->SetPanelTexture(PanelTex);
			MonsterAttack->SetWantGameState(GAME_STATE::BATTLE);
			MonsterAttack->init(L"text\\MonsterAttack.txt", m_vVariable);
			MonsterAttack->SetMap(GetTextFontWhite());
			MonsterAttack->SetCurrentPrintInitialPos(Vec2(56.f, 37.f));
			MonsterAttack->SetDelegateUse(true);
			MonsterAttack->SetEntity(this);
			MonsterAttack->SetDelegateFunc((DELEGATE_FUNC)&CStartLevel::MakeMeAttackAble);
			Instantiate(MonsterAttack, MonsterAttack->GetPos(), LAYER::TEXT);
			m_bMonsterAttackPrinted = true;

	
			
		}

		if (m_bIsMeAttakAble && m_bMonsterAttacked)
		{
			m_bMonsterAttackPrinted = false;
			m_bIsMeAttakAble = false;
			m_bMonsterAttacked = false;


			// 실제로 대미지를 준다.
			CSkills* SkillSet = CSkills::GetInst();
			map<wstring, bool(CSkills::*)(CPokemon*, CPokemon*)> Map = SkillSet->GetSkillMap();
			SkillSet->SetAttacker(m_pEnemyPokemonBattle);
			SkillSet->SetDefender(m_pMyPokemonBattle);
			bool (CSkills:: * p)(CPokemon*, CPokemon*) = SkillSet->GetSkillMap().find(m_wMonsterSkillName)->second;
			bool IsDead = (SkillSet->*(Map.find(m_wMonsterSkillName)->second))(m_pEnemyPokemonBattle, m_pMyPokemonBattle);



			tEvent NextGameStateDetail;
			NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
			NextGameStateDetail.wParam = (DWORD_PTR)this;
			NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::BATTLE_MAIN;
			CEventMgr::GetInst()->AddEvent(NextGameStateDetail);
		}



	}
	break;
	case GAME_STATE_DETAIL::ENEMY_DEAD:
	{
		if (!m_bFaintedPrinted)
		{
			// Faint Text출력하면서 Enemy Pokemon이 아래로 쓰러진다.
			CText* FaintText = new CText;
			CTexture* PanelTex = CResMgr::GetInst()->FindTexture(L"Battle_Text_Panel");
			vector<wstring> m_vVariable;
			m_vVariable.push_back(m_pEnemyPokemonBattle->GetName());
			FaintText->SetPos(Vec2(0.f, 448.f));
			FaintText->SetChooseGameState(true);
			FaintText->SetPanelTexture(PanelTex);
			FaintText->SetWantGameState(GAME_STATE::BATTLE);
			FaintText->init(L"text\\Fainted.txt", m_vVariable);
			FaintText->SetMap(GetTextFontWhite());
			FaintText->SetCurrentPrintInitialPos(Vec2(56.f, 37.f));
			FaintText->SetDelegateUse(true);
			FaintText->SetEntity(this);
			FaintText->SetDelegateFunc((DELEGATE_FUNC)&CStartLevel::MakeExpEarnAble);
			Instantiate(FaintText, FaintText->GetPos(), LAYER::TEXT);
			m_bFaintedPrinted = true;

			// Enemy Pokemon이 쓰러지는 부분 
			m_pEnemyPokemonBattle->SetRenderEndPos(Vec2(608.f, 192.f));
			m_pEnemyPokemonBattle->SetRenderSpeed(400.f);
			m_pEnemyPokemonBattle->SetRenderAttribute(Pokemon_Render_Atrribute::MOVE_DOWN);			
		}

		if (m_bIsExpEarnAble && !m_bEarnedExpPrinted && m_bMonsterFallDown)
		{



			// Earned Exp 를 출력하면서 포켓몬에게 경험치를 먹인다.
			CText* EarnedExp = new CText;
			CTexture* PanelTex = CResMgr::GetInst()->FindTexture(L"Battle_Text_Panel");
			vector<wstring> m_vVariable;
			m_vVariable.push_back(m_pMyPokemonBattle->GetName());
			m_vVariable.push_back(m_pEnemyPokemonBattle->GetWHauntedExp());
			EarnedExp->SetPos(Vec2(0.f, 448.f));
			EarnedExp->SetChooseGameState(true);
			EarnedExp->SetPanelTexture(PanelTex);
			EarnedExp->SetWantGameState(GAME_STATE::BATTLE);
			EarnedExp->init(L"text\\EarnedExp.txt", m_vVariable);
			EarnedExp->SetMap(GetTextFontWhite());
			EarnedExp->SetCurrentPrintInitialPos(Vec2(56.f, 37.f));
			EarnedExp->SetDelegateUse(true);
			EarnedExp->SetEntity(this);
			EarnedExp->SetDelegateFunc((DELEGATE_FUNC)&CStartLevel::MakeBattleEnded);
			Instantiate(EarnedExp, EarnedExp->GetPos(), LAYER::TEXT);
			m_bEarnedExpPrinted = true;

			// 경험치 획득하는 부분
			m_pMyPokemonBattle->SetCurrentEXP(m_pMyPokemonBattle->GetCurrentEXP() + m_pEnemyPokemonBattle->GetHauntedExp());
		}

		
		if (m_bIsBattleEnded)
		{
			m_bFaintedPrinted = false;
			m_bIsExpEarnAble = false;
			m_bIsBattleEnded = false;
			m_bEarnedExpPrinted = false;
			m_bMonsterFallDown = false;
			RunAwayCleanUp();
		}


		
		

	}
	break;
	}

 




	// Battle이 일어나는 곳으로 카메라를 옮긴다.


}

void CStartLevel::AttackTextPrint(int _Index)
{
	CHUD* hud = nullptr;

	vector<CObj*> Layer = GetLayer(LAYER::HUD);
	for (int i = 0; i < Layer.size(); ++i)
	{
		if (Layer[i]->GetName() == L"Skill_Select")
		{
			hud = (CHUD*)Layer[i];
		}
	}

	CText* PlayerAttack = new CText;
	CTexture* PanelTex = CResMgr::GetInst()->FindTexture(L"Battle_Text_Panel");
	vector<wstring> m_vVariable;
	m_vVariable.push_back(m_pMyPokemonBattle->GetName());
	m_vVariable.push_back(m_pMyPokemonBattle->GetSkillSet()[_Index].s_Name);  // 내 포켓몬으로 수정해야한다.
	PlayerAttack->SetPos(Vec2(0.f, 448.f));
	PlayerAttack->SetChooseGameState(true);
	PlayerAttack->SetPanelTexture(PanelTex);
	PlayerAttack->SetWantGameState(GAME_STATE::BATTLE);
	PlayerAttack->init(L"text\\PlayerAttack.txt", m_vVariable);
	PlayerAttack->SetMap(GetTextFontWhite());
	PlayerAttack->SetDelegateUse(true);
	PlayerAttack->SetEntity(hud);
	PlayerAttack->SetCurrentPrintInitialPos(Vec2(56.f, 37.f));
	PlayerAttack->SetDelegateFunc((DELEGATE_FUNC)&CSkill_Select::FindSkill);
	Instantiate(PlayerAttack, PlayerAttack->GetPos(), LAYER::TEXT);

}

void CStartLevel::ToBattle_Main()
{
	tEvent NextGameStateDetail;
	NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
	NextGameStateDetail.wParam = (DWORD_PTR)this;
	NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::BATTLE_MAIN;
	CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

}


void CStartLevel::BattleItoA(HDC _dc, Vec2 _StartPos, int _ChangeNumber, int _OffsetX, int _OffsetY)
{
	wchar_t TempStr[5] = { '\0', '\0', '\0', '\0', '\0' };
	Vec2    AccPos = Vec2(0.f, 0.f);

	_itow_s(_ChangeNumber, TempStr, 10);

	map<const wchar_t, const wchar_t*> Map = m_BattleFont;

	for (int j = 0; j < 4; ++j)
	{
		if (TempStr[j] == '\0')
			continue;

		else if (TempStr[j] == 65278)
			break;

		const wchar_t* Texture = (Map.find(TempStr[j]))->second;


		tPartTextureInfo* FontTexture = CResMgr::GetInst()->FindPartTexture(Texture);



		TransparentBlt(_dc,
			(int)(_StartPos.x + _OffsetX + AccPos.x),
			(int)(_StartPos.y + _OffsetY),
			(int)FontTexture->m_size.x,
			(int)FontTexture->m_size.y,
			FontTexture->m_pTexture->GetDC(),
			(int)FontTexture->m_vStartPos.x, (int)FontTexture->m_vStartPos.y,
			(int)FontTexture->m_size.x,
			(int)FontTexture->m_size.y,
			RGB(255, 0, 255));

		AccPos += Vec2(FontTexture->m_size.x, 0.f);
	}
}

void CStartLevel::MakeExpEarnAble()
{
	 m_bIsExpEarnAble = true; 

	 CSound* pSound = CResMgr::GetInst()->FindSound(L"Victory_BGM");
	 pSound->SetPosition(1);
	 pSound->PlayToBGM();
}

void CStartLevel::MakeBattleEnded()
{
	 m_bIsBattleEnded = true; 
	 
	 
}

void CStartLevel::MakeMeAttackAble()
{
	m_bIsMeAttakAble = true; 
	m_bMonsterAttacked = true;
}

void CStartLevel::RunAwayCleanUp()
{
	CSound* pSound = CResMgr::GetInst()->FindSound(L"Dungeon_BGM");
	pSound->SetPosition(0);
	pSound->PlayToBGM(true);

	CSound* pSSound = CResMgr::GetInst()->FindSound(L"Run_Away_BGM");
	pSSound->SetPosition(0);
	pSSound->Play(false);


	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)this;
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::GAME_PLAY;
	CEventMgr::GetInst()->AddEvent(NextGameState);

	tEvent NextGameStateDetail;
	NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
	NextGameStateDetail.wParam = (DWORD_PTR)this;
	NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::NONE;
	CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

	DeleteObject(LAYER::BACKGROUND);

	// 카메라 위치 변경
	CCamera::GetInst()->SetLook(m_vResetCamera);
	m_pMainCharacter->SetPos(m_vResetCamera);

	m_pEnemyPokemonBattle->SetPos(Vec2(-352.f, 0.f));
	m_pEnemyPokemonBattle->SetHealthBarPos(Vec2(-400.f, 50.f));
	m_pEnemyPokemonBattle->SetBattlePrintHealth(false);
	m_pEnemyPokemonBattle->SetRenderAttribute(Pokemon_Render_Atrribute::NONE);

	for (int i = 0; i < m_pPokemonInventory->GetMaxIndex(); ++i)
	{
		m_pPokemonInventory->GetPokemonVector()[i]->SetHealthBarPos(Vec2(970.f, 257.f));
	}
	//m_pMyPokemonBattle->SetHealthBarPos(Vec2(970.f, 257.f));

	for (int i = 0; i < m_pPokemonInventory->GetMaxIndex(); ++i)
	{
		m_pPokemonInventory->GetPokemonVector()[i]->SetPos(Vec2(-200.f, -200.f));
	}

	for (int i = 0; i < m_pPokemonInventory->GetMaxIndex(); ++i)
	{
		m_pPokemonInventory->GetPokemonVector()[i]->SetRenderAttribute(Pokemon_Render_Atrribute::NONE);
	}

	for (int i = 0; i < 4; ++i)
	{
		m_pEnemyPokemonSet[i]->SetCurrentHP(m_pEnemyPokemonSet[i]->GetHPMax());
	}

	//m_pMyPokemonBattle->SetPos(Vec2(-200.f, -200.f));
	m_pMyPokemonBattle->SetBattlePrintHealth(false);
	m_pMyPokemonBattle->SetRenderAttribute(Pokemon_Render_Atrribute::NONE);
	m_pMainCharacter->SetPokemonSummoned(false);
	m_pMainCharacter->SetCurrentTexNum(0);
	m_pMainCharacter->SetBattleMoveAttribute(Battle_Move_Attribute::NONE);


	m_bIsEnemyPanelPrinted = false;
	m_bBattle_EncounterFinished = false;
	m_pMainCharacter->ResetBallPos();

 
	m_bBattle_CameraMoved = false;
	m_bCameraEffect1Used = false;
	 
	m_bAppearedPrinted = false;
	m_bPokemonThrowed = false;
	m_bIsThrowAble = false;
	m_bPokemonSummonReady = false;
	m_bBattle_Main_HUD_Created = false;
	


	 
}



 
