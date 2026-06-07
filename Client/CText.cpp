#include "pch.h"
#include "CText.h"
#include "CPathMgr.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CTimeMgr.h"
#include "CKeyMgr.h"
#include "CLevelMgr.h"
#include "Clevel.h"
#include "CProbe.h"
#include "CEventMgr.h"
#include "CStartLevel.h"

CText::CText() :
	m_CurrentIndex(0),
	m_vCurrentPrintStartPos(Vec2(56.f, 24.f)),
	m_vCurrentPrintInitialPos(Vec2(56.f, 24.f)),
	m_bPanelprinted(false),
	m_FirstLine{},
	m_FirstLineIndex(0),
	m_bTextInFirstLine(true),
	m_bIsTextEnded(false),
	m_bChooseGameState(false)
{
	m_pPanelTexture = CResMgr::GetInst()->LoadTexture(L"TextPanel", L"texture\\Panel\\TextPanel.bmp");
	m_vPanelPos = Vec2(5.f, 480.f);
	m_Map = dynamic_cast<CStartLevel*>(CLevelMgr::GetInst()->GetCurLevel())->GetTextFont();
}

CText::~CText()
{
	if (m_bDelegateUse)
	{
		(m_pEntity->*m_pDelegate)();
	}
}



void CText::init(const wstring& _strRelativePath, vector<wstring> _Variable)
{
	m_vVariable = _Variable;

	wstring strFilePath = CPathMgr::GetInst()->GetContentPath();
	strFilePath += _strRelativePath;
	
	// 파일 입출력
	FILE* pFile = nullptr;
	errno_t iErrNum = _wfopen_s(&pFile, strFilePath.c_str(), L"rt");

	if (nullptr == pFile)
	{
		wchar_t szStr[256] = {};
		wsprintf(szStr, L"Text Load 실패, Error Number : %d", iErrNum);
		MessageBox(nullptr, szStr, L"Text Load실패", MB_OK);
		return;
	}

	//LoadWString(m_AllText, pFile);

	size_t iSize = 0;
	fseek(pFile, 0, SEEK_END);
	iSize = ftell(pFile);
	rewind(pFile);

	wchar_t dummy;
	wchar_t szBuff[256] = {};

	fread(&dummy, sizeof(wchar_t), 1, pFile);
	fread(szBuff, sizeof(wchar_t), iSize-1, pFile);
	m_AllText = szBuff;

	fclose(pFile);
}

void CText::EnterLane()
{
	wchar_t Zero = L'\0';

	//memset(m_FirstLine, Zero, sizeof(wchar_t) * 30);
	memset(m_SecondLine, Zero, sizeof(wchar_t) * 30);

	if (m_bTextInFirstLine)
	{
		m_bTextInFirstLine = false;
	}

	else
	{
		//m_CurrentFirstLinePos = m_CurrentSecondLinePos;
		//memcpy(m_FirstLine, m_SecondLine, sizeof(wchar_t) * 30);

		/*m_CurrentSecondLinePos = 0;
		memset(m_SecondLine, Zero, sizeof(wchar_t) * 30);*/
	}

}

 

void CText::tick()
{
	//m_iAllTextIndex = 0;
	m_bTextInFirstLine = true;
	m_iAllTextIndex = m_iAllTexAccIndex;
	m_CurrentVariablePos = m_CurrentAccVariablePos;

	memset(m_FirstLine, L'\0', sizeof(wchar_t) * 30);

	if (m_bTextInFirstLine)
	{
		for ( ; m_iAllTextIndex < m_AllText.length(); ++m_iAllTextIndex)
		{
			if (m_AllText[m_iAllTextIndex] == L'\r')
			{
				// '\r' '\n' 이 Enter 쳤을시 나오기 때문에 하나더 스킵해줘야 한다.
				m_iAllTextIndex++;
				m_iAllTextIndex++;
				EnterLane();
				break;
			}

			else if (m_AllText[m_iAllTextIndex] != L'@')
			{
				m_FirstLine[m_CurrentFirstLinePos] = m_AllText[m_iAllTextIndex];
				m_CurrentFirstLinePos++;
			}

			else
			{
				wstring TempVariable = m_vVariable[m_CurrentVariablePos];
				for (int j = 0; j < TempVariable.length(); ++j)
				{
					m_FirstLine[m_CurrentFirstLinePos] = TempVariable[j];
					m_CurrentFirstLinePos++;
				}
				m_CurrentVariablePos++;
			}
		}

		m_CurrentFirstLinePos = 0;
	}

	if(!m_bTextInFirstLine)
	{
		for (; m_iAllTextIndex < m_AllText.length(); ++m_iAllTextIndex)
		{
			if (m_AllText[m_iAllTextIndex] == L'\r')
			{
				// '\r' '\n' 이 Enter 쳤을시 나오기 때문에 하나더 스킵해줘야 한다.
				m_iAllTextIndex++;
				m_iAllTextIndex++;
				//EnterLane();
				break;
			}

			else if (m_AllText[m_iAllTextIndex] != L'@')
			{
				m_SecondLine[m_CurrentSecondLinePos] = m_AllText[m_iAllTextIndex];
				m_CurrentSecondLinePos++;
			}

			else
			{
				wstring TempVariable = m_vVariable[m_CurrentVariablePos];
				for (int j = 0; j < TempVariable.length(); ++j)
				{
					m_SecondLine[m_CurrentSecondLinePos] = TempVariable[j];
					m_CurrentSecondLinePos++;
				}
				m_CurrentVariablePos++;
			}
		}

		m_CurrentSecondLinePos = 0;
		
	}

	if (m_iAllTextIndex == m_AllText.length())
		m_bIsTextEnded = true;

	CalculateShowText();

	if (IsTap(KEY::C))
	{
		if (!m_CurrentTextAllPrinted)
			m_MaxIndex = 70;


		if (m_bIsTextEnded && m_CurrentTextAllPrinted)
		{
			CLevel* pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
			CProbe* pCurrentPorbe = dynamic_cast<CProbe*>(pCurrentLevel->GetLayer(LAYER::PROBE)[0]);
			pCurrentPorbe->SetPos(Vec2(0.f, 0.f));
			SetDead();

			CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
			CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);

			if (!m_bChooseGameState)
				pStartLevel->SetCurrentGameState(GAME_STATE::GAME_PLAY);
			else if (m_bChooseGameState)
			{
				CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(CLevelMgr::GetInst()->GetCurLevel());
				tEvent NextGameState;
				NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
				NextGameState.wParam = (DWORD_PTR)pStartLevel;
				NextGameState.lParam = (DWORD_PTR)GetWantGameState();
				CEventMgr::GetInst()->AddEvent(NextGameState);
			}
		}

		if (m_CurrentTextAllPrinted)
		{

			ResetTimer();

			m_iAllTexAccIndex = m_iAllTextIndex;
			m_CurrentAccVariablePos = m_CurrentVariablePos;
			EnterLane();
		}
	}

	
	int a = 0;
}

void CText::render(HDC _dc)
{
	// Panel 출력 부분
	TransparentBlt(
	_dc
	, int(GetPos().x)
	, int(GetPos().y)
	, m_pPanelTexture->Width()
	, m_pPanelTexture->Height()
	, m_pPanelTexture->GetDC()
	, 0, 0
	, m_pPanelTexture->Width()
	, m_pPanelTexture->Height()
	, RGB(255, 0, 255)
	);


	int Counter = m_MaxIndex;


	while (m_FirstLine[m_FirstLineIndex] != L'\0' && Counter > 0)
	{
		// 수정전부분 11.04
		/*m_CurrentChar = m_FirstLine[m_FirstLineIndex];
		tPartTextureInfo* ptex = CResMgr::GetInst()->FindPartTexture(m_CurrentChar);*/

		// 수정부분 11.04
		const wchar_t* Texture = (m_Map.find(m_FirstLine[m_FirstLineIndex]))->second;
		tPartTextureInfo* ptex = CResMgr::GetInst()->FindPartTexture(Texture);

		TransparentBlt(
			_dc
			, int(GetPos().x + m_vCurrentPrintStartPos.x)
			, int(GetPos().y + m_vCurrentPrintStartPos.y)
			, int(ptex->m_size.x)
			, int(ptex->m_size.y)
			, ptex->m_pTexture->GetDC()
			, int(ptex->m_vStartPos.x)
			, int(ptex->m_vStartPos.y)
			, int(ptex->m_size.x)
			, int(ptex->m_size.y)
			, RGB(255, 0, 255)
		);

		m_vCurrentPrintStartPos.x += ptex->m_size.x;
		m_FirstLineIndex++;
		Counter--;
	}

	float FirstLineFinalPos = m_vCurrentPrintStartPos.x;

	//m_FirstLineIndex = 0;
	//m_vCurrentPrintStartPos = Vec2(56.f, 24.f);
	m_vCurrentPrintStartPos = m_vCurrentPrintInitialPos;

	while (m_SecondLine[m_SecondLineIndex] != L'\0' && Counter > 0 )
	{
		// 수정전부분 11.04
		/*m_CurrentChar = m_SecondLine[m_SecondLineIndex];
		tPartTextureInfo* ptex = CResMgr::GetInst()->FindPartTexture(m_CurrentChar);*/

		// 수정부분 11.04
		const wchar_t* Texture = (m_Map.find(m_SecondLine[m_SecondLineIndex]))->second;
		tPartTextureInfo* ptex = CResMgr::GetInst()->FindPartTexture(Texture);

		TransparentBlt(
			_dc
			, int(GetPos().x + m_vCurrentPrintStartPos.x)
			, int(GetPos().y + m_vCurrentPrintStartPos.y + 64.f)
			, int(ptex->m_size.x)
			, int(ptex->m_size.y)
			, ptex->m_pTexture->GetDC()
			, int(ptex->m_vStartPos.x)
			, int(ptex->m_vStartPos.y)
			, int(ptex->m_size.x)
			, int(ptex->m_size.y)
			, RGB(255, 0, 255)
		);

		 

		m_vCurrentPrintStartPos.x += ptex->m_size.x;
		m_SecondLineIndex++;
		Counter--;
	}

	if (m_SecondLine[m_SecondLineIndex] == L'\0' && m_SecondLineIndex !=0)
	{
		m_CurrentTextAllPrinted = true;
	}

	if (m_bTextInFirstLine && m_bIsTextEnded && m_FirstLine[m_FirstLineIndex] == L'\0')
	{
		m_CurrentTextAllPrinted = true;
	}

	m_FirstLineIndex = 0;

	if (m_bIsTextEnded && m_CurrentTextAllPrinted)
	{
		
		CTexture* m_pEndButton = CResMgr::GetInst()->FindTexture(L"EndButton");

		float yPos;
		float xPos;
		if (m_bTextInFirstLine)
		{
			xPos = FirstLineFinalPos;
			yPos = 0.f;
		}
		else
		{
			yPos = 64.f;
			xPos = m_vCurrentPrintStartPos.x;
		}

		TransparentBlt(
			_dc
			, int(GetPos().x + xPos)
			, int(GetPos().y + m_vCurrentPrintStartPos.y + yPos)
			, int(m_pEndButton->Width())
			, int(m_pEndButton->Height())
			, m_pEndButton->GetDC()
			, 0
			, 0
			, int(m_pEndButton->Width())
			, int(m_pEndButton->Height())
			, RGB(255, 0, 255)
		);

	}

	m_SecondLineIndex = 0;
	//m_vCurrentPrintStartPos = Vec2(56.f, 24.f);
	m_vCurrentPrintStartPos = m_vCurrentPrintInitialPos;

	int a = 0;


}

void CText::CalculateShowText()
{
	m_fMaxTime += DT;

	if (m_fMaxTime > 0.05f)
	{
		m_MaxIndex += 1;
		m_fMaxTime = 0.f;
	}
	
}

void CText::ResetTimer()
{
	m_fMaxTime = 0.f;
	m_MaxIndex = 0;
	m_CurrentTextAllPrinted = false;
}




