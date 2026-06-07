#include "pch.h"
#include "CButton.h"

#include "CLevelMgr.h"
#include "CEditorLevel.h"

#include "CTexture.h"
#include "CMouse.h"


CButton::CButton()
	: m_pFunc(nullptr)	
	, m_pPressedTex(nullptr)
	, m_pHighlightTex(nullptr)
	, m_pInst(nullptr)
	, m_pDelegateFunc(nullptr)
	, m_pDelegateFunc_Button(nullptr)
	, m_bUsingTileImg(false)
	, m_eTileType(TILE_TYPE::NONE)
	, m_iXStart(0)
	, m_iYStart(0)
{
}

CButton::~CButton()
{
}

void CButton::render(HDC _dc)
{
	CTexture* pTargetTex = GetIdleTex();

	if (IsLbtnDown())
	{
		if(m_pPressedTex)
			pTargetTex = m_pPressedTex;
	}
	else if (IsMouseOn())
	{
		if (m_pHighlightTex)
			pTargetTex = m_pHighlightTex;
	}

	if (!pTargetTex)
	{
		CUI::render(_dc);
		return;
	}

	Vec2 vPos = GetFinalPos();
	
	if (m_bUsingTileImg == false)
		BitBlt(_dc, (int)vPos.x, (int)vPos.y, pTargetTex->Width(), pTargetTex->Height(), pTargetTex->GetDC(), 0, 0, SRCCOPY);
	else if (m_bUsingTileImg == true)
		BitBlt(_dc, (int)vPos.x, (int)vPos.y, TILE_SIZE, TILE_SIZE, pTargetTex->GetDC(), m_iXStart, m_iYStart, SRCCOPY);

	render_childUI(_dc);
}

void CButton::MouseLbtnClicked()
{
	if (nullptr != m_pFunc)
	{
		m_pFunc();

	}

	else if (m_pInst && m_pDelegateFunc_Button)
	{
		(m_pInst->*m_pDelegateFunc_Button)(this);
	}
	
	else if (m_pInst && m_pDelegateFunc)
	{
		(m_pInst->*m_pDelegateFunc)();
	}

}

void CButton::HoldTextInfo()
{
	if (m_bUsingTileImg) {
		CLevel* pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
		CMouse* pMouse = dynamic_cast<CMouse*>((pCurrentLevel->GetLayer(LAYER::MOUSE)).front());
		pMouse->SetTexture(GetIdleTex());
		pMouse->SetTextureStartPos(Vec2(m_iXStart, m_iYStart));
		pMouse->SetXSize(TILE_SIZE);
		pMouse->SetYSize(TILE_SIZE);
		pMouse->SetTileType(m_eTileType);
	}
}
