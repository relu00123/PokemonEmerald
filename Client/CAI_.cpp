#include "pch.h"
#include "CAI_.h"

#include "CState.h"


CAI_::CAI_(CObj* _pOwner)
	: CComponent(_pOwner)
	, m_pCurState(nullptr)
{
}

CAI_::~CAI_()
{
	map<wstring, CState*>::iterator iter =  m_mapState.begin();
	for (; iter != m_mapState.end(); ++iter)
	{
		DEL(iter->second);
	}
	m_mapState.clear();
}

void CAI_::final_tick()
{
	if (nullptr == m_pCurState)
		return;

	m_pCurState->finaltick();
}

void CAI_::AddState(const wstring& _strKey, CState* _pState)
{
	m_mapState.insert(make_pair(_strKey, _pState));
	_pState->m_pOwnerAI = this;
}


void CAI_::ChangeState(const wstring& _strStateName)
{
	CState* pNextState = FindState(_strStateName);
	assert(pNextState);

	if (nullptr != m_pCurState)
		m_pCurState->Exit();

	m_pCurState = pNextState;

	m_pCurState->Enter();
}