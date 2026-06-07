#include "pch.h"
#include "CProbe.h"
#include "CEngine.h"
#include "CCollider.h"
#include "CText.h"
#include "CLevelMgr.h"
#include "CLevel.h"
#include "CStartLevel.h"
#include "CEventMgr.h"
#include "CStore.h"
#include "CHUD.h"

CProbe::CProbe()
{
	//SetScale(Vec2((float)TILE_SIZE, (float)TILE_SIZE));
	CreateCollider();
	GetCollider()->SetScale(Vec2((float)TILE_SIZE - 1.1f, (float)TILE_SIZE - 1.1f));
	PokemonReceived = false;

	
}

CProbe::~CProbe()
{
}

void CProbe::tick()
{
	CObj::tick();
}

void CProbe::render(HDC _dc)
{
	CObj::render(_dc);
	
}

void CProbe::BeginOverlap(CCollider* _pOther)
{
	if (IsCollided == false)
	{
		if (_pOther->GetColliderType() == COLLIDER_TYPE::MOM)
		{

			CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
			CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);

			pStartLevel->SetCurrentGameState(GAME_STATE::TEXT);

			Vec2 vResolution = CEngine::GetInst()->GetResolution();

			CText* pNewText = new CText;
			vector<wstring> m_vVariable;
			m_vVariable.push_back(L"997");
			m_vVariable.push_back(L"777");
			pNewText->init(L"text\\Test1.txt", m_vVariable);
			Instantiate(pNewText, Vec2(5.f, 480.f), LAYER::TEXT);
		}

		else if (_pOther->GetColliderType() == COLLIDER_TYPE::CASHIER)
		{
			CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
			CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);

			pStartLevel->SetCurrentGameState(GAME_STATE::TEXT);

			Vec2 vResolution = CEngine::GetInst()->GetResolution();

			CText* pNewText = new CText;
			vector<wstring> m_vVariable;
			m_vVariable.push_back(L"1");
			//m_vVariable.push_back(L"997");
			//m_vVariable.push_back(L"777");
			pNewText->init(L"text\\Cashier.txt", m_vVariable);
			Instantiate(pNewText, Vec2(5.f, 480.f), LAYER::TEXT);
		}

		else if (_pOther->GetColliderType() == COLLIDER_TYPE::DOCTOR)
		{
			CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
			CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);
			if (PokemonReceived == false)
			{
				pStartLevel->Cheat();
				PokemonReceived = true;
			}

			pStartLevel->SetCurrentGameState(GAME_STATE::TEXT);

			Vec2 vResolution = CEngine::GetInst()->GetResolution();

			CText* pNewText = new CText;
			vector<wstring> m_vVariable;
			m_vVariable.push_back(L"1");
			//m_vVariable.push_back(L"997");
			//m_vVariable.push_back(L"777");
			pNewText->init(L"text\\Doctor.txt", m_vVariable);
			Instantiate(pNewText, Vec2(5.f, 480.f), LAYER::TEXT);
			

		}
	}


}

void CProbe::OnOverlap(CCollider* _pOther)
{
	IsCollided = true;

	
}

void CProbe::EndOverlap(CCollider* _pOther)
{
	IsCollided = false;

	if (_pOther->GetColliderType() == COLLIDER_TYPE::CASHIER)
	{
		CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
		CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);

		if (pStartLevel->GetCurrentGameState() == GAME_STATE::GAME_PLAY)
		{
			tEvent NextGameState;
			NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
			NextGameState.wParam = (DWORD_PTR)pStartLevel;
			NextGameState.lParam = (DWORD_PTR)GAME_STATE::STORE;
			CEventMgr::GetInst()->AddEvent(NextGameState);

			CStore* pStore = new CStore;
			//pStore->AddDelegateFunc(pStore, (DELEGATE_HUD)&CHUD::ToMainMenu);
			Instantiate(pStore, Vec2(0.f, 0.f), LAYER::HUD);
		}
	}
	
}


