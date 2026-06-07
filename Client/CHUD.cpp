#include "pch.h"
#include "CHUD.h"
#include "CTexture.h"
#include "CKeyMgr.h"
#include "CResMgr.h"
#include "CStartLevel.h"
#include "CLevelMgr.h"
#include "CEventMgr.h"
#include "CEventMgr.h"
#include "CPokemon.h"
#include "CAnimator.h"
#include "CAnimation.h"
#include "CLevel.h"

CHUD::CHUD()
	: m_pTexture(nullptr)
	, m_iIndex(0)
	, m_iMaxIndex(0)
	, m_eHudState(HUD_STATE::NONE)
	, m_iSelectIndex1(-1)
	, m_iSelectIndex2(-1)
{
	CResMgr::GetInst()->LoadTexture(L"MainMenu", L"texture\\HUD\\MainMenu.bmp");
	m_pArrowTexture = CResMgr::GetInst()->LoadTexture(L"Arrow", L"texture\\HUD\\Arrow.bmp");

	CLevel* pCurLevel = CLevelMgr::GetInst()->GetCurLevel();
	m_pStartLevel = dynamic_cast<CStartLevel*>(pCurLevel);
}

CHUD::~CHUD()
{
}

void CHUD::AddArrow(Vec2 _vNewArrowPos)
{
	m_iMaxIndex += 1;
	m_vArrowPos.push_back(_vNewArrowPos);
}

void CHUD::AddInitialArrow(Vec2 _vNewArrowPos)
{
	m_vArrowPos.push_back(_vNewArrowPos);
}

void CHUD::AddPokemon(CPokemon* _Pokemon)
{
	m_vpPokemon.push_back(_Pokemon);
}

void CHUD::SwapPokemon(int index1, int index2)
{
	CPokemon* Temp;
	Vec2      TempOffset;

	Temp = m_vpPokemon[index1];
	TempOffset = m_vpPokemon[index1]->GetOffset();

	m_vpPokemon[index1]->SetOffset(m_vpPokemon[index2]->GetOffset());
	m_vpPokemon[index2]->SetOffset(TempOffset);

	m_vpPokemon[index1] = m_vpPokemon[index2];
	
	m_vpPokemon[index2] = Temp;
	
}

void CHUD::EndMenu(void)
{
	CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
	CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);
	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)pStartLevel;
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::GAME_PLAY;
	CEventMgr::GetInst()->AddEvent(NextGameState);
}

void CHUD::ToMainMenu(void)
{
	CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
	CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);
	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)pStartLevel;
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::MENU;
	CEventMgr::GetInst()->AddEvent(NextGameState);
}

void CHUD::DoNothing(void)
{
	return;
}

void CHUD::CloseWhatToDo(void)
{
	vector<CObj*> pHUDLayer = m_pStartLevel->GetLayer(LAYER::HUD);

	for (int i = 0; i < pHUDLayer.size(); ++i)
	{
		if (pHUDLayer[i]->GetName() == L"Choose_What_To_Do")
		{
			//GetStartLevel()->SetCurrentDetailGameState(GAME_STATE_DETAIL::NONE);
			
			tEvent NextGameStateDetail;
			NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
			NextGameStateDetail.wParam = (DWORD_PTR)m_pStartLevel;
			NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::NONE;
			CEventMgr::GetInst()->AddEvent(NextGameStateDetail);
			


			pHUDLayer[i]->SetDead();
			break;
		}
	}


}

void CHUD::BattleCloseWhatToDo(void)
{
	vector<CObj*> pHUDLayer = m_pStartLevel->GetLayer(LAYER::HUD);

	for (int i = 0; i < pHUDLayer.size(); ++i)
	{
		if (pHUDLayer[i]->GetName() == L"Battle_Choose_What_To_Do")
		{
			//GetStartLevel()->SetCurrentDetailGameState(GAME_STATE_DETAIL::NONE);

			tEvent NextGameStateDetail;
			NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
			NextGameStateDetail.wParam = (DWORD_PTR)m_pStartLevel;
			NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::NONE;
			CEventMgr::GetInst()->AddEvent(NextGameStateDetail);



			pHUDLayer[i]->SetDead();
			break;
		}
	}
}

void CHUD::ChoosedPockemon(void)
{
	GetStartLevel()->SetCurrentDetailGameState(GAME_STATE_DETAIL::CHOOSE_POKEMON);

	if (GetStartLevel()->GetIsFromBattle() == false)
	{

		CHUD* Choose_What_To_Do = new CHUD;
		Choose_What_To_Do->SetName(L"Choose_What_To_Do");

		CTexture* Tex = CResMgr::GetInst()->FindTexture(L"What_To_Do_Choose_Panel");
		Choose_What_To_Do->SetTexture(Tex);

		Choose_What_To_Do->AddInitialArrow(Vec2(30.f, 40.f));
		Choose_What_To_Do->AddDelegateFunc(Choose_What_To_Do, (DELEGATE_HUD)&CHUD::DoNothing);

		Choose_What_To_Do->AddArrow(Vec2(30.f, 105.f));
		Choose_What_To_Do->AddDelegateFunc(Choose_What_To_Do, (DELEGATE_HUD)&CHUD::ChangePokemon);

		Choose_What_To_Do->AddArrow(Vec2(30.f, 170.f));
		Choose_What_To_Do->AddDelegateFunc(Choose_What_To_Do, (DELEGATE_HUD)&CHUD::DoNothing);

		Choose_What_To_Do->AddArrow(Vec2(30.f, 235.f));
		Choose_What_To_Do->AddDelegateFunc(Choose_What_To_Do, (DELEGATE_HUD)&CHUD::CloseWhatToDo);


		Instantiate(Choose_What_To_Do, Vec2(578.f, 325.f), LAYER::HUD);
	}

	else
	{
		CHUD* Battle_Choose_What_To_Do = new CHUD;
		Battle_Choose_What_To_Do->SetName(L"Battle_Choose_What_To_Do");

		CTexture* Tex = CResMgr::GetInst()->FindTexture(L"Battle_What_To_Do_Choose_Panel");
		Battle_Choose_What_To_Do->SetTexture(Tex);

		Battle_Choose_What_To_Do->AddInitialArrow(Vec2(30.f, 40.f));
		Battle_Choose_What_To_Do->AddDelegateFunc(Battle_Choose_What_To_Do, (DELEGATE_HUD)&CHUD::ChangePokemon);

		Battle_Choose_What_To_Do->AddArrow(Vec2(30.f, 105.f));
		Battle_Choose_What_To_Do->AddDelegateFunc(Battle_Choose_What_To_Do, (DELEGATE_HUD)&CHUD::DoNothing);

		Battle_Choose_What_To_Do->AddArrow(Vec2(30.f, 170.f));
		Battle_Choose_What_To_Do->AddDelegateFunc(Battle_Choose_What_To_Do, (DELEGATE_HUD)&CHUD::BattleCloseWhatToDo);

		Instantiate(Battle_Choose_What_To_Do, Vec2(578.f, 392.f), LAYER::HUD);
	}


	



}

void CHUD::ChangePokemon(void)
{
	if (GetStartLevel()->GetIsFromBattle() == false)
	{
		CloseWhatToDo();

		tEvent NextGameStateDetail;
		NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
		NextGameStateDetail.wParam = (DWORD_PTR)m_pStartLevel;
		NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::POKEMON_CHANGE_FIRST;
		CEventMgr::GetInst()->AddEvent(NextGameStateDetail);
	}

	else
	{
		BattleCloseWhatToDo();

		tEvent NextGameStateDetail;
		NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
		NextGameStateDetail.wParam = (DWORD_PTR)m_pStartLevel;
		NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::BATTLE_POKEMON_CHANGE_FIRST;
		CEventMgr::GetInst()->AddEvent(NextGameStateDetail);
	}
}

void CHUD::ToCharInventory(void)
{
	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)m_pStartLevel;
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::CHAR_INVENTORY;
	CEventMgr::GetInst()->AddEvent(NextGameState);

}

void CHUD::ToPokemonInventory(void)
{
	CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
	CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);
	tEvent NextGameState;
	NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
	NextGameState.wParam = (DWORD_PTR)pStartLevel;
	NextGameState.lParam = (DWORD_PTR)GAME_STATE::POKEMON_INVENTORY;
	CEventMgr::GetInst()->AddEvent(NextGameState);
	
	CLevel* pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
	vector<CObj*> HUDLAYER = pCurrentLevel->GetLayer(LAYER::HUD);
	
	CHUD* PokemonInventory = nullptr;


	for (int i = 0; i < HUDLAYER.size(); ++i)
	{

		if (HUDLAYER[i]->GetName() == L"PokemonInventory")
		{
			PokemonInventory = dynamic_cast<CHUD*>(HUDLAYER[i]);
			//PokemonInventory->SwapPokemon(0, 1);
		}
		
	}

	

	for (int i = 0; i < PokemonInventory->GetPokemonVector().size(); ++i)
	{
		wstring AnimationName = PokemonInventory->GetPokemonVector()[i]->GetInventoryTexture();
		PokemonInventory->GetPokemonVector()[i]->GetAnimator()->Play(AnimationName, true);

		//PokemonInventory->GetPokemonVector()[0]->SetCurrentHP(30);
	}

	
	
}

void CHUD::CustomItoA(HDC _dc, int _index, int _ChangeNumber, int _OffsetX, int _OffsetY)
{
	wchar_t TempStr[5] = { '\0', '\0', '\0', '\0', '\0' };
	Vec2    AccPos = Vec2(0.f, 0.f);

	_itow_s(_ChangeNumber, TempStr, 10);

	map<const wchar_t, const wchar_t*> Map = GetStartLevel()->GetInventoryFont();

	for (int j = 0; j < 4; ++j)
	{
		if (TempStr[j] == '\0')
			continue;

		else if (TempStr[j] == 65278)
			break;

		const wchar_t* Texture = (Map.find(TempStr[j]))->second;


		tPartTextureInfo* FontTexture = CResMgr::GetInst()->FindPartTexture(Texture);



		TransparentBlt(_dc,
			(int)(m_vArrowPos[_index].x + _OffsetX + AccPos.x),
			(int)(m_vArrowPos[_index].y + _OffsetY),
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

void CHUD::CustomItoA2(HDC _dc, Vec2 _StartPos, int _ChangeNumber, int _OffsetX, int _OffsetY)
{
	wchar_t TempStr[5] = { '\0', '\0', '\0', '\0', '\0' };
	Vec2    AccPos = Vec2(0.f, 0.f);

	_itow_s(_ChangeNumber, TempStr, 10);

	map<const wchar_t, const wchar_t*> Map = GetStartLevel()->GetFont();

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

void CHUD::AddDelegateFunc(CEntity* _pInst, DELEGATE_HUD _pFunc)
{
	m_vpEntity.push_back(_pInst);
	m_vpDelegateFunc.push_back(_pFunc);
}

void CHUD::SwapNextSelect(int _index1, int _index2)
{
	CEntity* TempEntity;
	DELEGATE_HUD TempDelegateFunc;
	Vec2 TempArrowPos;

	TempArrowPos = m_vArrowPos[_index2];
	TempDelegateFunc = m_vpDelegateFunc[_index2];
	TempEntity = m_vpEntity[_index2];

	m_vArrowPos[_index2] = m_vArrowPos[_index1];
	m_vpDelegateFunc[_index2] = m_vpDelegateFunc[_index1];
	m_vpEntity[_index2] = m_vpEntity[_index1];

	m_vArrowPos[_index1] = TempArrowPos;
	m_vpDelegateFunc[_index1] = TempDelegateFunc;
	m_vpEntity[_index1] = TempEntity;
}

void CHUD::FocusPokemonRender(HDC _dc)
{
	CTexture* FocusSelection = nullptr;

	// 메인 포켓몬인 경우
	if (m_iIndex == 0)
	{
		FocusSelection = CResMgr::GetInst()->FindTexture(L"MainPokemonFocus");
	}

	else if (m_iIndex == m_iMaxIndex)
	{
		FocusSelection = CResMgr::GetInst()->FindTexture(L"Pokemon_Inventory_Exit");
	}

	else
	{
		FocusSelection = CResMgr::GetInst()->FindTexture(L"SparePokemonFocus");
	}

	CTexture* IdleSelection = CResMgr::GetInst()->FindTexture(L"SparePokemon");

	for (int i = 0; i < m_vpPokemon.size(); ++i)
	{
		if (i != 0)
		{
			 

			TransparentBlt(_dc,
				(int)m_vArrowPos[i].x,
				(int)m_vArrowPos[i].y,
				IdleSelection->Width(),
				IdleSelection->Height(),
				IdleSelection->GetDC(),
				0,
				0,
				IdleSelection->Width(),
				IdleSelection->Height(),
				RGB(255, 0, 255));
		}
	}


	BitBlt(_dc,
		(int)m_vArrowPos[m_iIndex].x,
		(int)m_vArrowPos[m_iIndex].y,
		FocusSelection->Width(),
		FocusSelection->Height(),
		FocusSelection->GetDC(),
		0,
		0,
		SRCCOPY);

	
	
	 

}

void CHUD::PokemonRender(HDC _dc)
{
	// 포켓몬볼 출력
	CTexture* PokeBallTexture;

	for (int i = 0; i <= m_iMaxIndex; ++i)
	{
		Vec2 offset;
		if (i == m_iIndex)
		{
			PokeBallTexture = CResMgr::GetInst()->FindTexture(L"OpenedMonsterBall");
			offset = Vec2(0.f, -2.f);
		}
		else
		{
			PokeBallTexture = CResMgr::GetInst()->FindTexture(L"ClosedMonsterBall");
			offset = Vec2(0.f, 3.f);
		}

		if (i == 0)
		{
			offset += Vec2(0.f, -40.f);
		}
		else if (i == m_iMaxIndex)
		{
			offset += Vec2(27.f, -10.f);
		}


		TransparentBlt(_dc
			, (int)m_vArrowPos[i].x - PokeBallTexture->Width() / 2 + (int)offset.x
			, (int)m_vArrowPos[i].y + (int)offset.y
			, PokeBallTexture->Width()
			, PokeBallTexture->Height()
			, PokeBallTexture->GetDC()
			, 0, 0
			, PokeBallTexture->Width()
			, PokeBallTexture->Height()
			, RGB(255, 0, 255));
	}



	// 체력바 Texture 출력, 이름 출력, Lv출력
	CTexture* pHelath = CResMgr::GetInst()->FindTexture(L"Inventory_Health");

	for (int i = 0; i < m_vpPokemon.size(); ++i)
	{
		CPokemon* Pokemon = m_vpPokemon[i];

		// 체력 관련된 부분
		float HpRatio = (float)m_vpPokemon[i]->GetCurrentHP() / (float)m_vpPokemon[i]->GetHPMax();

		// 이름 출력 관련된 부분
		wstring PokemonName = m_vpPokemon[i]->GetName();
		Vec2 AccStartPos = Vec2(0.f, 0.f);


		if (i == 0)
		{
			// 체력출력
			BitBlt(_dc,
				(int)m_vArrowPos[i].x + 96,
				(int)m_vArrowPos[i].y + 132,
				(int)(pHelath->Width() * HpRatio),
				pHelath->Height(),
				pHelath->GetDC(),
				0,
				0,
				SRCCOPY);

			// 포켓몬 이름 출력
			for (int j = 0; j < PokemonName.size(); ++j)
			{
				wchar_t character = PokemonName[j];
				map<const wchar_t, const wchar_t*> Map = GetStartLevel()->GetInventoryFont();
				const wchar_t* Texture = (Map.find(character))->second;




				tPartTextureInfo* FontTexture = CResMgr::GetInst()->FindPartTexture(Texture);

				TransparentBlt(_dc
					, (int)(m_vArrowPos[i].x + AccStartPos.x + 96)
					, (int)(m_vArrowPos[i].y + AccStartPos.y + 52)
					, (int)FontTexture->m_size.x
					, (int)FontTexture->m_size.y
					, FontTexture->m_pTexture->GetDC()
					, (int)FontTexture->m_vStartPos.x, (int)FontTexture->m_vStartPos.y
					, (int)FontTexture->m_size.x
					, (int)FontTexture->m_size.y
					, RGB(255, 0, 255));

				AccStartPos += Vec2(FontTexture->m_size.x, 0.f);

			}

			// Level Font 출력
			CTexture* LevelFont = CResMgr::GetInst()->FindTexture(L"Level_Font");


			TransparentBlt(_dc,
				(int)m_vArrowPos[i].x + 40 + 96,
				(int)(m_vArrowPos[i].y + 56 + 32),
				(int)LevelFont->Width(),
				(int)LevelFont->Height(),
				LevelFont->GetDC(),
				0, 0,
				(int)LevelFont->Width(),
				(int)LevelFont->Height(),
				RGB(255, 0, 255));

			// Level 출력
			CustomItoA(_dc, i, Pokemon->GetLevel(), 171, 88);

			// Current 체력 출력
			CustomItoA(_dc, i, Pokemon->GetCurrentHP(), 153, 155);

			// Max HP 출력
			CustomItoA(_dc, i, Pokemon->GetHPMax(), 233, 155);
		}

		else
		{
			// 체력 출력
			BitBlt(_dc,
				(int)m_vArrowPos[i].x + 352,
				(int)m_vArrowPos[i].y + 32,
				(int)(pHelath->Width() * HpRatio),
				pHelath->Height(),
				pHelath->GetDC(),
				0,
				0,
				SRCCOPY);

			// 포켓몬 이름 출력
			for (int j = 0; j < PokemonName.size(); ++j)
			{
				wchar_t character = PokemonName[j];
				map<const wchar_t, const wchar_t*> Map = GetStartLevel()->GetInventoryFont();
				const wchar_t* Texture = (Map.find(character))->second;




				tPartTextureInfo* FontTexture = CResMgr::GetInst()->FindPartTexture(Texture);

				TransparentBlt(_dc
					, (int)(m_vArrowPos[i].x + AccStartPos.x + 96)
					, (int)(m_vArrowPos[i].y + AccStartPos.y + 16)
					, (int)FontTexture->m_size.x
					, (int)FontTexture->m_size.y
					, FontTexture->m_pTexture->GetDC()
					, (int)FontTexture->m_vStartPos.x, (int)FontTexture->m_vStartPos.y
					, (int)FontTexture->m_size.x
					, (int)FontTexture->m_size.y
					, RGB(255, 0, 255));

				AccStartPos += Vec2(FontTexture->m_size.x, 0.f);

			}

			// Level Font 출력
			CTexture* LevelFont = CResMgr::GetInst()->FindTexture(L"Level_Font");


			TransparentBlt(_dc,
				(int)m_vArrowPos[i].x + 40 + 96,
				(int)(m_vArrowPos[i].y + 20 + 32),
				(int)LevelFont->Width(),
				(int)LevelFont->Height(),
				LevelFont->GetDC(),
				0, 0,
				(int)LevelFont->Width(),
				(int)LevelFont->Height(),
				RGB(255, 0, 255));


			// Level출력
			CustomItoA(_dc, i, Pokemon->GetLevel(), 171, 52);

			// Current 체력 출력
			CustomItoA(_dc, i, Pokemon->GetCurrentHP(), 408, 55);

			// Max HP 출력
			CustomItoA(_dc, i, Pokemon->GetHPMax(), 488, 55);



		}

	}
}

void CHUD::ChangePokemonRender(HDC _dc)
{
	CTexture* Change_First = nullptr;
	CTexture* Change_Second = nullptr;

	if (m_iSelectIndex1 == -1)
	{
		return;
	}

	else if (m_iSelectIndex1 == 0)
	{
		Change_First = CResMgr::GetInst()->FindTexture(L"MainChangePokemon");
	}

	else
	{
		Change_First = CResMgr::GetInst()->FindTexture(L"ChangePokemon");
	}

	TransparentBlt(_dc,
		(int)m_vArrowPos[m_iSelectIndex1].x,
		(int)m_vArrowPos[m_iSelectIndex1].y,
		Change_First->Width(),
		Change_First->Height(),
		Change_First->GetDC(),
		0,
		0,
		Change_First->Width(),
		Change_First->Height(),
		RGB(255, 0, 255));

	if (m_iIndex == m_iMaxIndex)
	{
		return;
	}

	else if (m_iIndex == 0)
	{
		Change_Second = CResMgr::GetInst()->FindTexture(L"MainChangePokemonFocus");
	}

	else
	{
		Change_Second = CResMgr::GetInst()->FindTexture(L"ChangePokemonFocus");
	}

	TransparentBlt(_dc,
		(int)m_vArrowPos[m_iIndex].x,
		(int)m_vArrowPos[m_iIndex].y,
		Change_Second->Width(),
		Change_Second->Height(),
		Change_Second->GetDC(),
		0,
		0,
		Change_Second->Width(),
		Change_Second->Height(),
		RGB(255, 0, 255));
}

void CHUD::tick()
{
	CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
	CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);

	GAME_STATE CurrentGameState = pStartLevel->GetCurrentGameState();

	switch (m_eHudState)
	{
	case HUD_STATE::MENU:
	{
		if (CurrentGameState == GAME_STATE::MENU)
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

	}
	break;
		
	case HUD_STATE::POKEMON_INVENTORY:
	{
		GAME_STATE_DETAIL DetailGameState = GetStartLevel()->GetCurrentDetailGameState();
		if (CurrentGameState == GAME_STATE::POKEMON_INVENTORY && DetailGameState == GAME_STATE_DETAIL::NONE  && GetStartLevel()->GetIsFromBattle() == false)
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
					SelectIndex1(m_iIndex);
					(m_vpEntity[m_iIndex]->*m_vpDelegateFunc[m_iIndex])();
			}
		}

		else if (CurrentGameState == GAME_STATE::POKEMON_INVENTORY && DetailGameState == GAME_STATE_DETAIL::NONE && GetStartLevel()->GetIsFromBattle() == true)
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
				SelectIndex1(m_iIndex);
				(m_vpEntity[m_iIndex]->*m_vpDelegateFunc[m_iIndex])();
			}
		}

		else if (CurrentGameState == GAME_STATE::POKEMON_INVENTORY && DetailGameState == GAME_STATE_DETAIL::POKEMON_CHANGE_FIRST)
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
				if (m_iIndex != m_iMaxIndex)
				{
					SelectIndex2(m_iIndex);

					// 서로다른 2개의 포켓몬을 골랐을 경우 바꿔준다.
					if (m_iSelectIndex1 != m_iSelectIndex2)
					{
						SwapPokemon(m_iSelectIndex1, m_iSelectIndex2);
						GetStartLevel()->SetMyPokmeonBattle(m_vpPokemon[0]);
					}

					// 다시 Selection 값을 초기화 해준다 (-1 으로)
					m_iSelectIndex1 = -1;
					m_iSelectIndex2 = -1;

					// 다시 Normal한 형태로 바꿔준다.
					tEvent NextGameStateDetail;
					NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
					NextGameStateDetail.wParam = (DWORD_PTR)m_pStartLevel;
					NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::NONE;
					CEventMgr::GetInst()->AddEvent(NextGameStateDetail);


				}
			}

		}
		else if (CurrentGameState == GAME_STATE::POKEMON_INVENTORY && DetailGameState == GAME_STATE_DETAIL::BATTLE_POKEMON_CHANGE_FIRST)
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
				if (m_iIndex != m_iMaxIndex)
				{
					SelectIndex2(m_iIndex);

					// 서로다른 2개의 포켓몬을 골랐을 경우 바꿔준다.
					if (m_iSelectIndex1 != m_iSelectIndex2)
					{
						for (int i = 0; i < m_iMaxIndex; ++i)
						{
							m_vpPokemon[i]->SetHealthBarPos(Vec2(970.f, 257.f));
						}
						//m_vpPokemon[0]->SetHealthBarPos(Vec2(970.f, 257.f));
						SwapPokemon(m_iSelectIndex1, m_iSelectIndex2);
						GetStartLevel()->SetPokemonSummonReady(true);
						GetStartLevel()->SetMyPokmeonBattle(m_vpPokemon[0]);
					}

					// 다시 Selection 값을 초기화 해준다 (-1 으로)
					m_iSelectIndex1 = -1;
					m_iSelectIndex2 = -1;

					// 다시 Normal한 형태로 바꿔준다.
					tEvent NextGameStateDetail;
					NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
					NextGameStateDetail.wParam = (DWORD_PTR)m_pStartLevel;
					NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::BATTLE_MAIN;
					CEventMgr::GetInst()->AddEvent(NextGameStateDetail);

					tEvent NextGameState;
					NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
					NextGameState.wParam = (DWORD_PTR)m_pStartLevel;
					NextGameState.lParam = (DWORD_PTR)GAME_STATE::BATTLE;
					CEventMgr::GetInst()->AddEvent(NextGameState);

					m_pStartLevel->SetIsFromBattle(false);
				}
			}
		}
	}
		break;
	case HUD_STATE::NONE:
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
	default:
		break;
	}
}

void CHUD::render(HDC _dc)
{
	CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
	CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);
	
	GAME_STATE CurrentGamestate = pStartLevel->GetCurrentGameState();
	GAME_STATE_DETAIL CurrentGameStateDetail = pStartLevel->GetCurrentDetailGameState();

	switch (m_eHudState)
	{
	case HUD_STATE::MENU:
	{
		if (CurrentGamestate == GAME_STATE::MENU)
		{
			BitBlt(_dc,
				(int)GetPos().x,
				(int)GetPos().y,
				m_pTexture->Width(),
				m_pTexture->Height(),
				m_pTexture->GetDC(),
				0,
				0,
				SRCCOPY);

			// 화살표 출력
			BitBlt(_dc,
				(int)(GetPos().x + m_vArrowPos[m_iIndex].x),
				(int)(GetPos().y + m_vArrowPos[m_iIndex].y),
				m_pArrowTexture->Width(),
				m_pArrowTexture->Height(),
				m_pArrowTexture->GetDC(),
				0,
				0,
				SRCCOPY);
		}
	}
		break;
	case HUD_STATE::POKEMON_INVENTORY:
	{
		if (CurrentGamestate == GAME_STATE::POKEMON_INVENTORY)
		{
			BitBlt(_dc,
				(int)GetPos().x,
				(int)GetPos().y,
				m_pTexture->Width(),
				m_pTexture->Height(),
				m_pTexture->GetDC(),
				0,
				0,
				SRCCOPY);

			BitBlt(_dc,
				(int)(GetPos().x + m_vArrowPos[m_iIndex].x),
				(int)(GetPos().y + m_vArrowPos[m_iIndex].y),
				m_pArrowTexture->Width(),
				m_pArrowTexture->Height(),
				m_pArrowTexture->GetDC(),
				0,
				0,
				SRCCOPY);

			FocusPokemonRender(_dc);

			// 포켓몬을 선택하세요 Panel 출력하기 

			switch (CurrentGameStateDetail)
			{
			case GAME_STATE_DETAIL::CHOOSE_POKEMON:
			{
				CTexture* What_To_Do_PanelTex = CResMgr::GetInst()->FindTexture(L"What_To_Do_Panel");

				TransparentBlt(_dc,
					4,
					516,
					What_To_Do_PanelTex->Width(),
					What_To_Do_PanelTex->Height(),
					What_To_Do_PanelTex->GetDC(),
					0,
					0,
					What_To_Do_PanelTex->Width(),
					What_To_Do_PanelTex->Height(),
					RGB(255, 0, 255));

			}
				break;
			case GAME_STATE_DETAIL::POKEMON_CHANGE_FIRST:
			{
				CTexture* Where_To_Move = CResMgr::GetInst()->FindTexture(L"Where_To_Move_Panel");

				TransparentBlt(_dc,
					4,
					516,
					Where_To_Move->Width(),
					Where_To_Move->Height(),
					Where_To_Move->GetDC(),
					0,
					0,
					Where_To_Move->Width(),
					Where_To_Move->Height(),
					RGB(255, 0, 255));

				ChangePokemonRender(_dc);
			}
				break;
			case GAME_STATE_DETAIL::NONE:
			{
				CTexture* Choose_Pokemon_Tex = CResMgr::GetInst()->FindTexture(L"Choose_Pokemon_Panel");

				TransparentBlt(_dc,
					4,
					516,
					Choose_Pokemon_Tex->Width(),
					Choose_Pokemon_Tex->Height(),
					Choose_Pokemon_Tex->GetDC(),
					0,
					0,
					Choose_Pokemon_Tex->Width(),
					Choose_Pokemon_Tex->Height(),
					RGB(255, 0, 255));
			}
				break;
			default:
				break;
			}

			PokemonRender(_dc);

			

			
		}
	}
	break;

	case HUD_STATE::NONE:
	{
		CTexture* HUDTex = GetTexture();

		TransparentBlt(_dc,
			(int)GetPos().x,
			(int)GetPos().y,
			HUDTex->Width(),
			HUDTex->Height(),
			HUDTex->GetDC(),
			0,
			0,
			HUDTex->Width(),
			HUDTex->Height(),
			RGB(255, 0, 255));

		// 화살표 출력
		BitBlt(_dc,
			(int)(GetPos().x + m_vArrowPos[m_iIndex].x),
			(int)(GetPos().y + m_vArrowPos[m_iIndex].y),
			m_pArrowTexture->Width(),
			m_pArrowTexture->Height(),
			m_pArrowTexture->GetDC(),
			0,
			0,
			SRCCOPY);
	}
	 
		break;
	default:
		break;
	}
}


