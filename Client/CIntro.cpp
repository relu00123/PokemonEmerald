#include "pch.h"
#include "CIntro.h"
#include "CKeyMgr.h"
#include "CPlayer.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CSound.h"
#include "CSoundMgr.h"
 


CIntro::CIntro() :
	m_iIndex(0),
	m_iMaxIndex(2)
{
	m_pTextures[0] = CResMgr::GetInst()->LoadTexture(L"Continue_Game", L"texture\\Intro\\Continue_Game.bmp");
	m_pTextures[1] = CResMgr::GetInst()->LoadTexture(L"New_Game", L"texture\\Intro\\New_Game.bmp");
	m_pTextures[2] = CResMgr::GetInst()->LoadTexture(L"End_Game", L"texture\\Intro\\End_Game.bmp");
	
	CResMgr::GetInst()->LoadSound(L"Select_BGM", L"sound\\Select_BGM.wav");
}

CIntro::~CIntro()
{
}


void CIntro::PlusIndex()
{
	 if (m_iIndex < m_iMaxIndex) 
		 m_iIndex += 1; 

	 CSound* pSound = CResMgr::GetInst()->FindSound(L"Select_BGM");
	 pSound->SetPosition(50);
	 pSound->PlayToBGM(false);
}

void CIntro::MinusIndex()
{
	 if (m_iIndex > 0)
		 m_iIndex -= 1; 
	 CSound* pSound = CResMgr::GetInst()->FindSound(L"Select_BGM");
	 pSound->SetPosition(50);
	 pSound->PlayToBGM(false);
}

void CIntro::init()
{
	// Player »ý¼º
	CObj* pObj = new CPlayer;
	pObj->SetPos(Vec2(500.f, 100.f));
	pObj->SetScale(Vec2(100.f, 100.f));

	AddObject(pObj, LAYER::PLAYER);
}

void CIntro::render(HDC _dc)
{
	BitBlt(_dc, 0, 0, 960, 640, m_pTextures[m_iIndex]->GetDC(), 0, 0, SRCCOPY);
}

void CIntro::tick()
{
	CLevel::tick();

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
		if (m_iIndex == 0)
		{
			ChangeLevel(LEVEL_TYPE::START);
		}
		else if (m_iIndex == 1)
		{
			ChangeLevel(LEVEL_TYPE::EDITOR);

		}
	}





	/*if (IsTap(KEY::ENTER))
	{
		ChangeLevel(LEVEL_TYPE::START);
	}*/
}

void CIntro::Enter()
{
	init();
}

void CIntro::Exit()
{
	DeleteAllObject();
}
