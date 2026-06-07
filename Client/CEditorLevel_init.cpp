#include "pch.h"
#include "CEditorLevel.h"
#include "CPathMgr.h"
#include "CKeyMgr.h"
#include "CLevelMgr.h"
#include "CEngine.h"
#include "CCamera.h"
#include "CResMgr.h"
#include "CTexture.h"
#include "CTile.h"
#include "CUI.h"
#include "CPanelUI.h"
#include "CButton.h"
#include "resource.h"
#include "CEventMgr.h"
#include "CMouse.h"
#include "CCollider.h"

void CEditorLevel::init()
{
	// 카메라 시점
	Vec2 vResolution = CEngine::GetInst()->GetResolution();
	CCamera::GetInst()->SetLook(vResolution / 2.f);

	// 타일이 사용할 아틀라스 이미지 로딩
	CResMgr::GetInst()->LoadTexture(L"Test2", L"texture\\TEST2.bmp");
	CTexture* pTex = CResMgr::GetInst()->LoadTexture(L"INTERIOR", L"texture\\INTERIOR.bmp");
	CResMgr::GetInst()->LoadTexture(L"EXTERIOR", L"texture\\EXTERIOR.bmp");
	CResMgr::GetInst()->LoadTexture(L"ITEMS", L"texture\\ITEM.bmp");
	CResMgr::GetInst()->LoadTexture(L"FRONT", L"texture\\FRONT.bmp");
	CResMgr::GetInst()->LoadTexture(L"NPC", L"texture\\NPC.bmp");

	// NPC 이미지들 로딩
	CResMgr::GetInst()->LoadTexture(L"DOCTOR", L"texture\\NPC\\Doctor.bmp");
	CResMgr::GetInst()->LoadTexture(L"MOM", L"texture\\NPC\\Mom.bmp");
	CResMgr::GetInst()->LoadTexture(L"NURSE", L"texture\\NPC\\Nurse.bmp");
	CResMgr::GetInst()->LoadTexture(L"CASHIER", L"texture\\NPC\\Cashier.bmp");
	
	// UI 배치
	CreateUI();

	// 마우스 오브젝트 생성
	m_pMouse = new CMouse;
	AddObject(m_pMouse, LAYER::MOUSE);

	//// 타일 생성
	//CreateTile(2, 2, 0, 0, MAP_NAME::NONE);
	//AddCreatedMap(2, 2, 0, 0, MAP_NAME::NONE);
	////CreateTile(3, 3, 300, 300, MAP_NAME::FIRST);
	////AddCreatedMap(3, 3, 300, 300, MAP_NAME::FIRST);

	//// 각 타일에다가 사용할 아틀라스 이미지와, 이미지 인덱스를 세팅해준다.
	//const vector<CObj*>& vecTile = GetLayer(LAYER::TILE);
	//for (size_t i = 0; i < vecTile.size(); ++i)
	//{
	//	if (((CTile*)vecTile[i])->GetMapName() == MAP_NAME::NONE)
	//	{
	//		((CTile*)vecTile[i])->SetAtlas(pTex);
	//		//((CTile*)vecTile[i])->SetImgIdx((int)4);
	//		((CTile*)vecTile[i])->SetTextureStartPos(Vec2(64.f, 0.f));
	//	}

	//	if (((CTile*)vecTile[i])->GetMapName() == MAP_NAME::FIRST)
	//	{
	//		((CTile*)vecTile[i])->SetAtlas(pTex);
	//		//((CTile*)vecTile[i])->SetImgIdx((int)3);
	//		((CTile*)vecTile[i])->SetTextureStartPos(Vec2(256.f, 0.f));
	//	}
	//}
}

void CEditorLevel::CreateUI()
{
	Vec2 vResolution = CEngine::GetInst()->GetResolution();

	// Button 이 사용할 텍스쳐
	CTexture* pTileSetPanelTex = CResMgr::GetInst()->LoadTexture(L"TileSet_Panel", L"texture\\Panel\\TileSet_Panel.bmp");
	CTexture* pTileSetChoosePanelTex = CResMgr::GetInst()->LoadTexture(L"TileSet_Choose_Panel", L"texture\\Panel\\TileSetChoose_Panel.bmp");
	CTexture* pInteriorBtnTex = CResMgr::GetInst()->LoadTexture(L"Interior_Btn", L"texture\\Button\\Interior_btn.bmp");
	CTexture* pExteriorBtnTex = CResMgr::GetInst()->LoadTexture(L"Exterior_Btn", L"texture\\Button\\Exterior_btn.bmp");
	CTexture* pNPCBtnTex = CResMgr::GetInst()->LoadTexture(L"NPC_Btn", L"texture\\Button\\NPC_btn.bmp");
	CTexture* pItemBtnTex = CResMgr::GetInst()->LoadTexture(L"Item_Btn", L"texture\\Button\\Item_btn.bmp");
	CTexture* pEtcBtnTex = CResMgr::GetInst()->LoadTexture(L"Etc_Btn", L"texture\\Button\\Etc_btn.bmp");
	CTexture* pSaveBtnTex = CResMgr::GetInst()->LoadTexture(L"Save_Btn", L"texture\\Button\\Save_btn.bmp");
	CTexture* pLoadBtnTex = CResMgr::GetInst()->LoadTexture(L"Load_Btn", L"texture\\Button\\Load_Btn.bmp");
	CTexture* pClickedBtnTex = CResMgr::GetInst()->LoadTexture(L"Clicked_Btn", L"texture\\Button\\Clicked_btn.bmp");
	CTexture* pPreviousBtnTex = CResMgr::GetInst()->LoadTexture(L"Previous_Btn", L"texture\\Button\\Previous_btn.bmp");
	CTexture* pNextBtnTex = CResMgr::GetInst()->LoadTexture(L"Next_Btn", L"texture\\Button\\Next_btn.bmp");
	CTexture* pFrontBtnTex = CResMgr::GetInst()->LoadTexture(L"Front_Btn", L"texture\\Button\\Front_btn.bmp");

	// 테스트 이미지 로딩
	CTexture* pTestText = CResMgr::GetInst()->LoadTexture(L"Test", L"texture\\TEST.bmp");
	CTexture* pTestText2 = CResMgr::GetInst()->FindTexture(L"Test2");


	// TileSet Panel UI
	CPanelUI* pTileSetPanelUI = new CPanelUI;
	pTileSetPanelUI->SetIdleTex(pTileSetPanelTex);
	pTileSetPanelUI->SetPos(Vec2(vResolution.x - (pTileSetPanelTex->Width() + 20.f), 150.f));

	// Texture Choose Panel UI
	CPanelUI* pTileChoosePanelUI = new CPanelUI;
	pTileChoosePanelUI->SetIdleTex(pTileSetChoosePanelTex);
	pTileChoosePanelUI->SetPos(Vec2(vResolution.x - (pTileSetChoosePanelTex->Width() + 20.f), 20.f));

	m_pCurrentTileTexture = CResMgr::GetInst()->FindTexture(L"INTERIOR");
	
	int index = 0;
	for (int i = 0; i < TILE_EDITOR_COLUMN; ++i)
	{
		for (int j = 0; j < TILE_EDITOR_ROW; ++j)
		{
			m_TextureChoose[index] = new CButton;
			m_TextureChoose[index]->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
			m_TextureChoose[index]->SetPos(Vec2(UINT(j * TILE_SIZE + 20 + (j*20)), UINT(i * TILE_SIZE + 20 + (i*20))));
			CTexture* pUseTexture = CResMgr::GetInst()->FindTexture(L"INTERIOR");
			m_TextureChoose[index]->SetUsingTileImage(true);
			m_TextureChoose[index]->SetIdleTex(pUseTexture);
			m_TextureChoose[index]->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
			m_TextureChoose[index]->SetTileStartPos(64 * j, 64 * i);
			m_TextureChoose[index]->SetPressedTex(pTestText2);
			m_TextureChoose[index]->SetDelegate(m_TextureChoose[index], (DELEGATE)&CButton::HoldTextInfo);
			pTileSetPanelUI->AddChildUI(m_TextureChoose[index]);
			index++;
		}
	}
	 
	for (int i = 0; i <  TILE_EDITOR_COLUMN; ++i)
	{
		for (int j = 0; j < TILE_EDITOR_ROW; ++j)
		{
			Index.push_back(make_pair(j, i));
		}
	}

	// Interior 버튼
	CButton* pInteriorBtn = new CButton;
	pInteriorBtn->SetScale(Vec2(64.f, 30.f));
	pInteriorBtn->SetPos(Vec2(20.f, 20.f));
	pInteriorBtn->SetDelegate_Button(this, (DELEGATE_BUTTON)&CEditorLevel::ChangeButtonTextures);
	pInteriorBtn->SetIdleTex(pInteriorBtnTex);
	pInteriorBtn->SetPressedTex(pClickedBtnTex);
	pInteriorBtn->SetName(L"INTERIOR");

	// Exterior 버튼
	CButton* pExteriorBtn = pInteriorBtn->Clone();
	pExteriorBtn->SetPos(Vec2(104.f, 20.f));
	pExteriorBtn->SetIdleTex(pExteriorBtnTex);
	pExteriorBtn->SetName(L"EXTERIOR");

	// ETC 버튼
	CButton* pEtcBtn = pInteriorBtn->Clone();
	pEtcBtn->SetPos(Vec2(188.f, 20.f));
	pEtcBtn->SetIdleTex(pEtcBtnTex);
	pEtcBtn->SetName(L"COLLIDERS");

	// Item 버튼
	CButton* pItemBtn = pInteriorBtn->Clone();
	pItemBtn->SetPos(Vec2(272.f, 20.f));
	pItemBtn->SetIdleTex(pItemBtnTex);
	pItemBtn->SetName(L"ITEM_BUTTON");

	// Front 버튼
	CButton* pFrontBtn = pInteriorBtn->Clone();
	pFrontBtn->SetPos(Vec2(188.f, 70.f));
	pFrontBtn->SetIdleTex(pFrontBtnTex);
	pFrontBtn->SetName(L"FRONT_BUTTON");

	// NPC 버튼
	CButton* pNPCBtn = pInteriorBtn->Clone();
	pNPCBtn->SetPos(Vec2(272.f, 70.f));
	pNPCBtn->SetIdleTex(pNPCBtnTex);
	pNPCBtn->SetName(L"NPC_BUTTON");

	// Save 버튼
	CButton* pSaveBtn = new CButton;
	pSaveBtn->SetPos(Vec2(20.f, 70.f));
	pSaveBtn->SetIdleTex(pSaveBtnTex);
	pSaveBtn->SetPressedTex(pClickedBtnTex);
	pSaveBtn->SetDelegate(this, (DELEGATE)&CEditorLevel::SaveTile);
	pSaveBtn->SetName(L"SAVE_BUTTON");

	// Load 버튼
	CButton* pLoadBtn = new CButton;
	pLoadBtn->SetPos(Vec2(104.f, 70.f));
	pLoadBtn->SetIdleTex(pLoadBtnTex);
	pLoadBtn->SetPressedTex(pClickedBtnTex);
	pLoadBtn->SetDelegate(this, (DELEGATE)&CEditorLevel::LoadTile);
	pLoadBtn->SetName(L"LOAD_BUTTON");

	// 다음 페이지 버튼
	CButton* pNextBtn_ = new CButton;
	pNextBtn_->SetScale(Vec2(22.f, 30.f));
	pNextBtn_->SetPos(Vec2(398.f, 70.f));
	pNextBtn_->SetIdleTex(pNextBtnTex);
	pNextBtn_->SetPressedTex(pNextBtnTex);
	pNextBtn_->SetDelegate(this, (DELEGATE)&CEditorLevel::PlusPageNum);
	pNextBtn_->SetName(L"TileSetNextBtn");

	// 이전 페이지 버튼
	CButton* pPreviousBtn_ = pNextBtn_->Clone();
	pPreviousBtn_->SetPos(Vec2(356.f, 70.f));
	pPreviousBtn_->SetIdleTex(pPreviousBtnTex);
	pPreviousBtn_->SetPressedTex(pPreviousBtnTex);
	pPreviousBtn_->SetDelegate(this, (DELEGATE)&CEditorLevel::MinusPageNum);
	pPreviousBtn_->SetName(L"TileSetMinusBtn");

	pTileChoosePanelUI->AddChildUI(pInteriorBtn);
	pTileChoosePanelUI->AddChildUI(pExteriorBtn);
	pTileChoosePanelUI->AddChildUI(pEtcBtn);
	pTileChoosePanelUI->AddChildUI(pItemBtn);
	pTileChoosePanelUI->AddChildUI(pSaveBtn);
	pTileChoosePanelUI->AddChildUI(pLoadBtn);
	pTileChoosePanelUI->AddChildUI(pNextBtn_);
	pTileChoosePanelUI->AddChildUI(pPreviousBtn_);
	pTileChoosePanelUI->AddChildUI(pFrontBtn);
	pTileChoosePanelUI->AddChildUI(pNPCBtn);

	AddObject(pTileSetPanelUI, LAYER::UI);
	AddObject(pTileChoosePanelUI, LAYER::UI);

	m_CurrentButton = pInteriorBtn;	
}