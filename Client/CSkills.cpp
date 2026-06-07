#include "pch.h"
#include "CSkills.h"
#include "CEngine.h"
#include "CPokemon.h"

CSkills::CSkills()
{

}

CSkills::~CSkills()
{
}


void CSkills::init()
{
	m_Skills.insert(make_pair(L"BasicAttack", &CSkills::BasicAttack));
}

bool CSkills::BasicAttack(CPokemon* _Attacker, CPokemon* _Defender)
{
	_Defender->SetCurrentHP(_Defender->GetCurrentHP() - 30);

	if (_Defender->GetCurrentHP() <= 0)
	{
		_Defender->SetCurrentHP(0);
		return true;
	}

	else
	{
		return false;
	}

}
