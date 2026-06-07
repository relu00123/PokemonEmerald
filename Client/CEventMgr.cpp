#include "pch.h"
#include "CEventMgr.h"

#include "CLevelMgr.h"
#include "CLevel.h"
#include "CObj.h"

#include "CAI_.h"
#include "CState.h"
#include "CStartLevel.h"

CEventMgr::CEventMgr()
{

}

CEventMgr::~CEventMgr()
{

}

void CEventMgr::tick()
{
	// 삭제예정 오브젝트 삭제
	for (size_t i = 0; i < m_vecGarbage.size(); ++i)
	{
		delete m_vecGarbage[i];
	}
	m_vecGarbage.clear();

	//// 삭제예정 콜라이더 삭제
	//for (size_t i = 0; i < m_vecGarbageCollider.size(); ++i)
	//{
	//	delete m_vecGarbageCollider[i];
	//}
	//m_vecGarbageCollider.clear();


	// 이벤트 처리
	for (size_t i = 0; i < m_vecEvent.size(); ++i)
	{
		switch (m_vecEvent[i].eType)
		{
		case EVENT_TYPE::CREATE_OBJECT: // wParam : Object Adress, lParam : Layer
		{
			CLevel* pCurLevel = CLevelMgr::GetInst()->GetCurLevel();

			CObj* pNewObj = (CObj*)m_vecEvent[i].wParam;
			LAYER eLayer = (LAYER)m_vecEvent[i].lParam;

			pCurLevel->AddObject(pNewObj, eLayer);
		}
			break;
		case EVENT_TYPE::DELETE_OBJECT:
		{
			// 삭제예정 오브젝트를 Dead 상태로 두고 Garbage 에 넣는다.
			CObj* pObj = (CObj*)m_vecEvent[i].wParam;

			// 낮을 확률로 같은 tick 에서 동시에 같은 오브젝트를 삭제요청 한 경우를 방어
			if (false == pObj->m_bDead)
			{
				m_vecGarbage.push_back(pObj);
				pObj->m_bDead = true;
			}			
		}
			break;


		case EVENT_TYPE::LEVEL_CHANGE:
		{
			// wParam : Next Level Type
			LEVEL_TYPE eNextLevel = (LEVEL_TYPE)m_vecEvent[i].wParam;
			CLevelMgr::GetInst()->ChangeLevel(eNextLevel);
		}
			break;
		case EVENT_TYPE::CHANGE_AI_STATE:
		{
			// wParam : AI Component Adress, lParam : Next State Name
			CAI_* pAI = (CAI_*)m_vecEvent[i].wParam;
			const wchar_t* pName = (const wchar_t*)m_vecEvent[i].lParam;
			pAI->ChangeState(pName);	
		}
			break;
		case EVENT_TYPE::CHANGE_GAME_STATE:
		{
			// wParam : CurrentLevel
			// lParam : Change Game State
			CStartLevel* pStartLevel =(CStartLevel*)m_vecEvent[i].wParam;
			pStartLevel->SetCurrentGameState((GAME_STATE)m_vecEvent[i].lParam);
		}
			break;
		case EVENT_TYPE::CHANGE_GAME_STATE_DETAIL:
		{
			// wParam :: CurrentLevel
			// lParam :: Change Game State Detail
			CStartLevel* pStartLevel = (CStartLevel*)m_vecEvent[i].wParam;
			pStartLevel->SetCurrentDetailGameState((GAME_STATE_DETAIL)m_vecEvent[i].lParam);
			
		}
			break;
		//case EVENT_TYPE::DELETE_COLLIDER:
		//{
		//	// 삭제예정 오브젝트를 Dead 상태로 두고 Garbage 에 넣는다.
		//	CObj* pObj = (CObj*)m_vecEvent[i].wParam;

		//	// 낮을 확률로 같은 tick 에서 동시에 같은 오브젝트를 삭제요청 한 경우를 방어
		//	if (false == pObj->m_bDead)
		//	{
		//		m_vecGarbageCollider.push_back(pObj->GetCollider());
		//	}
		//}
		//	break;

		default:
			break;
		}
	}

	m_vecEvent.clear();
}
