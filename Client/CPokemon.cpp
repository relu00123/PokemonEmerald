#include "pch.h"
#include "CPokemon.h"
#include "CAnimator.h"
#include "CAnimation.h"
#include "CLevelMgr.h"
#include "CLevel.h"
#include "CResMgr.h"
#include "CStartLevel.h"
#include "CEngine.h"
#include "CCamera.h"
#include "CStartLevel.h"
#include "CTexture.h"
#include "CTimeMgr.h"

Vec2 CPokemon::CurrentGamePos()
{
	Vec2 Look = CCamera::GetInst()->GetLook();
	Vec2 Resolution = CEngine::GetInst()->GetResolution();
	Vec2 TopLeftInGame = Look - Resolution / 2;
	return TopLeftInGame;
}

void CPokemon::SkillSetInit()
{
	m_aSkillSet[0] = { L"BasicAttack", 10, 10 };
	m_aSkillSet[1] = { L"BasicAttack", 20, 20 };
	m_aSkillSet[2] = { L"BasicAttack", 30, 30 };
	m_aSkillSet[3] = { L"BasicAttack", 40, 40 };
}

void CPokemon::Create_Pokemon(const wstring& _strKey, CTexture* _BattleTexture, int _MaxHP, int _Level, Vec2 _vPos, Vec2 _MiniPokemonOffset)
{
	//CTexture* check = CResMgr::GetInst()->FindTexture(_strKey);
	SetInventoryTexture(_strKey);
	int a = 0;
	m_pBattleTexture = _BattleTexture;
	m_iHPMax = _MaxHP;
	m_iCurrentHP = _MaxHP;
	m_iLevel = _Level;
	SetOffset(_MiniPokemonOffset);
	Instantiate(this, _vPos, LAYER::POKEMON);

	
}

CPokemon::CPokemon() :
	m_bBattlePrintHealthAvailable(false),
	m_iHauntedExp(10),
	m_sHauntedExp(L"10"),
	m_vPokemonOffset(Vec2(0.f, 0.f))
{
	CreateAnimator();

	CLevel* pCurLevel = CLevelMgr::GetInst()->GetCurLevel();
	m_pStartLevel = dynamic_cast<CStartLevel*>(pCurLevel);

	SkillSetInit();

}

CPokemon::~CPokemon()
{
}

void CPokemon::tick()
{
	CLevel* pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
	CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(pCurrentLevel);
	GAME_STATE CurrentGameState = pStartLevel->GetCurrentGameState();

	if (CurrentGameState == GAME_STATE::POKEMON_INVENTORY)
	{
		SetPos(CurrentGamePos() + GetOffset());
	}

	if (m_pStartLevel->GetCurrentGameState() == GAME_STATE::BATTLE)
	{

		 

		if ( float(m_iCurrentHP) / m_iHPMax > 0.5)
		{
			SetHealtBarTex( CResMgr::GetInst()->FindTexture(L"Battle_Health_Green"));
		}
		else if ( (float)(m_iCurrentHP) / m_iHPMax < 0.15)
		{
			SetHealtBarTex( CResMgr::GetInst()->FindTexture(L"Battle_Health_Red"));
		}
		else
		{
			SetHealtBarTex( CResMgr::GetInst()->FindTexture(L"Battle_Health_Yellow"));
		}
	}


	CObj::tick();
}

void CPokemon::render(HDC _dc)
{
	CLevel* pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
	CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(pCurrentLevel);
	GAME_STATE CurrentGameState = pStartLevel->GetCurrentGameState();

	if (CurrentGameState == GAME_STATE::POKEMON_INVENTORY)
	{
		CObj::render(_dc);
	}

	if (m_pStartLevel->GetCurrentGameState() == GAME_STATE::BATTLE)
	{
		CTexture* Check = m_pHealthBarTex;

		bool a = GetStartLevel()->GetIsEnemyPanelPrinted();

		switch (m_eRnderAttribute)
		{
		case Pokemon_Render_Atrribute::MOVE_LEFT:
			break;
		case Pokemon_Render_Atrribute::MOVER_RIGHT:
		{
			if (GetPos().x < m_vRenderEndPos.x)
			{
				SetPos(Vec2(GetPos().x    + m_fRenderSpeed * DT, GetPos().y  ));
			}
			else if (GetPos().x > m_vRenderEndPos.x)
			{
				m_bBattlePrintHealthAvailable = true;
			}
			else
			{
				SetPos(m_vRenderEndPos);
			}
	
			TransparentBlt(_dc, int(GetPos().x + m_vPokemonOffset.x), int(GetPos().y + m_vPokemonOffset.y), m_pBattleTexture->Width()  , m_pBattleTexture->Height()  ,
				m_pBattleTexture->GetDC(), 0, 0, m_pBattleTexture->Width(), m_pBattleTexture->Height(), RGB(255, 0, 255));

			// 체력바 출력 부분
			if (m_bBattlePrintHealthAvailable)
			{
				if (m_vHealthBarPos.x < m_vHealthBarEndPos.x)
				{
					SetHealthBarPos(Vec2(m_vHealthBarPos.x + m_fRenderSpeed * DT, m_vHealthBarPos.y));
				}
				else
				{
					GetStartLevel()->SetIsEnemyPanelPrinted(true);
					SetHealthBarPos(m_vHealthBarEndPos);
				}

				TransparentBlt(_dc,  int(m_vHealthBarPos.x), int(m_vHealthBarPos.y), m_pHealthPanelTex->Width(), m_pHealthPanelTex->Height(),
					m_pHealthPanelTex->GetDC(), 0, 0, m_pHealthPanelTex->Width(), m_pHealthPanelTex->Height(), RGB(255, 0, 255));

				// 체력 출력부분
				TransparentBlt(_dc, int(m_vHealthBarPos.x + 156.f ), int(m_vHealthBarPos.y + 68.f), m_pHealthBarTex->Width() * m_iCurrentHP / m_iHPMax, m_pHealthBarTex->Height(),
					m_pHealthBarTex->GetDC(), 0, 0, m_pHealthBarTex->Width(), m_pHealthBarTex->Height(), RGB(255, 0, 255));

				// 포켓몬 이름 출력 부분
				GetStartLevel()->BattleItoA(_dc, Vec2(302.f, 20.f) + m_vHealthBarPos, this->GetLevel(), 0, 0);

				// 이름 출력 관련된 부분
				wstring PokemonName = GetName();
				Vec2 AccStartPos = Vec2(0.f, 0.f);

				// 포켓몬 이름 출력
				for (int j = 0; j < PokemonName.size(); ++j)
				{
					wchar_t character = PokemonName[j];
					map<const wchar_t, const wchar_t*> Map = GetStartLevel()->GetBattleFont();
					const wchar_t* Texture = (Map.find(character))->second;

					tPartTextureInfo* FontTexture = CResMgr::GetInst()->FindPartTexture(Texture);

					TransparentBlt(_dc
						, (int)(m_vHealthBarPos.x + AccStartPos.x + 35)
						, (int)(m_vHealthBarPos.y + AccStartPos.y + 20)
						, (int)FontTexture->m_size.x
						, (int)FontTexture->m_size.y
						, FontTexture->m_pTexture->GetDC()
						, (int)FontTexture->m_vStartPos.x, (int)FontTexture->m_vStartPos.y
						, (int)FontTexture->m_size.x
						, (int)FontTexture->m_size.y
						, RGB(255, 0, 255));

					AccStartPos += Vec2(FontTexture->m_size.x, 0.f);

				}
				
			}
		}
			break;
		case Pokemon_Render_Atrribute::MOVE_DOWN:
		{
			if (GetPos().y < m_vRenderEndPos.y)
			{
				SetPos(Vec2(GetPos().x   , GetPos().y   + m_fRenderSpeed * DT));
			}
			else if (GetPos().y > m_vRenderEndPos.y)
			{
				GetStartLevel()->MakeMonsterFallDown();
			}
			else
			{
				SetPos(m_vRenderEndPos);
			}

			TransparentBlt(_dc, int(GetPos().x), int(GetPos().y ), m_pBattleTexture->Width(), m_pBattleTexture->Height() - int(GetPos().y),
				m_pBattleTexture->GetDC(), 0, 0, m_pBattleTexture->Width(), m_pBattleTexture->Height() - int(GetPos().y), RGB(255, 0, 255));
			 

		}
			break;
		case Pokemon_Render_Atrribute::SUMMON:
		{
			TransparentBlt(_dc, int(GetPos().x + m_vPokemonOffset.x), int(GetPos().y + m_vPokemonOffset.y), m_pBattleTextureMine->Width(), m_pBattleTextureMine->Height(),
				m_pBattleTextureMine->GetDC(), 0, 0, m_pBattleTextureMine->Width(), m_pBattleTextureMine->Height(), RGB(255, 0, 255));

			m_bBattlePrintHealthAvailable = true;

			// 체력바 출력 부분
			if (m_bBattlePrintHealthAvailable)
			{

				if (m_vHealthBarEndPos.x < m_vHealthBarPos.x)
				{
					SetHealthBarPos(Vec2(m_vHealthBarPos.x - m_fRenderSpeed * DT, m_vHealthBarPos.y));
				}
				else
				{
					GetStartLevel()->SetBattleEncounteredFinished(true);
					SetHealthBarPos(m_vHealthBarEndPos);
				}

				TransparentBlt(_dc, int(m_vHealthBarPos.x), int(m_vHealthBarPos.y), m_pHealthPanelTex->Width(), m_pHealthPanelTex->Height(),
					m_pHealthPanelTex->GetDC(), 0, 0, m_pHealthPanelTex->Width(), m_pHealthPanelTex->Height(), RGB(255, 0, 255));

				// 체력 출력 부분
				TransparentBlt(_dc, int(m_vHealthBarPos.x + 156.f + 36.f), int(m_vHealthBarPos.y + 68.f), m_pHealthBarTex->Width() * m_iCurrentHP / m_iHPMax, m_pHealthBarTex->Height(),
					m_pHealthBarTex->GetDC(), 0, 0, m_pHealthBarTex->Width(), m_pHealthBarTex->Height(), RGB(255, 0, 255));
				 
				GetStartLevel()->BattleItoA(_dc, Vec2(302.f, 20.f) + Vec2(36.f, 0.f)+  m_vHealthBarPos, this->GetLevel(), 0, 0);

				CTexture* why = m_pEXPTex;

				// 경험치 출력
				BitBlt(_dc, int(m_vHealthBarPos.x + 128.f), int(m_vHealthBarPos.y + 132.f), m_pEXPTex->Width()* m_iCurrentEXP / m_iEXPMax, m_pEXPTex->Height(),
					m_pEXPTex->GetDC(), 0, 0, SRCCOPY);
					
				// 이름 출력 관련된 부분
				wstring PokemonName = GetName();
				Vec2 AccStartPos = Vec2(0.f, 0.f);

				// 포켓몬 이름 출력
				for (int j = 0; j < PokemonName.size(); ++j)
				{
					wchar_t character = PokemonName[j];
					map<const wchar_t, const wchar_t*> Map = GetStartLevel()->GetBattleFont();
					const wchar_t* Texture = (Map.find(character))->second;

					tPartTextureInfo* FontTexture = CResMgr::GetInst()->FindPartTexture(Texture);

					TransparentBlt(_dc
						, (int)(m_vHealthBarPos.x + AccStartPos.x + 35 + 36)
						, (int)(m_vHealthBarPos.y + AccStartPos.y + 20)
						, (int)FontTexture->m_size.x
						, (int)FontTexture->m_size.y
						, FontTexture->m_pTexture->GetDC()
						, (int)FontTexture->m_vStartPos.x, (int)FontTexture->m_vStartPos.y
						, (int)FontTexture->m_size.x
						, (int)FontTexture->m_size.y
						, RGB(255, 0, 255));

					AccStartPos += Vec2(FontTexture->m_size.x, 0.f);

				}

			 

			}

		}
		break;
		case Pokemon_Render_Atrribute::NONE:
		{
			/*TransparentBlt(_dc, 0, 0, m_pBattleTexture->Width(), m_pBattleTexture->Height(),
				m_pBattleTexture->GetDC(), 0, 0, m_pBattleTexture->Width(), m_pBattleTexture->Height(), RGB(255, 0, 255));*/
		}
			break;
		default:
			break;
		}


		//// 수정수정수정수정수정
		//GetStartLevel()->SetIsEnemyPanelPrinted(false);
		//GetStartLevel()->SetBattleEncounteredFinished(false);
	 
	}

	 
}

void CPokemon::BeginOverlap(CCollider* _pOther)
{
}


