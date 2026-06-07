#pragma once
class CPokemon;

class CSkills
{
	SINGLE(CSkills);

private:
	CPokemon* m_pAttacker;
	CPokemon* m_pDefender;
	

	map< wstring, bool (CSkills::*)(CPokemon*, CPokemon*) >  m_Skills;
	//map< wstring, DELEGATE_SKILLS>  m_Skills;

public:
	void init();
	bool BasicAttack(CPokemon* _Attacker, CPokemon* _Defender);

public:
	CPokemon*  GetAttacker() { return m_pAttacker; }
	void SetAttacker(CPokemon* _pokemon) { m_pAttacker = _pokemon; }

	CPokemon* GetDefender() { return m_pDefender; }
	void SetDefender(CPokemon* _pokemon) { m_pDefender = _pokemon; }

	map<wstring, bool(CSkills::*)(CPokemon*, CPokemon*)> GetSkillMap() { return m_Skills; }
	 

	
};
