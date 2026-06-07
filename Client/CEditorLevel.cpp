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
#include "CButton.h"
#include "CMouse.h"
#include "resource.h"
#include "CCollider.h"
#include "CMouse.h"
#include "CEventMgr.h"
#include "CItem.h"
#include "CFrontTile.h"
#include "CNPC.h"
 

CEditorLevel::CEditorLevel()
	: m_hMenu(nullptr)
	, m_eMode(EDITOR_MODE::TILE)
	, m_TextureChoose{}
	, m_pMouse(nullptr)
	, m_iCreatedMapCount(0)
	, m_vCreatedMapInfo{}
	, m_iPageNum(0)
	, m_pCurrentTileTexture(nullptr)
	, Index{}
	, m_CurrentButton(nullptr)
	, m_vTPPosition{}
{
}

CEditorLevel::~CEditorLevel()
{
	if(nullptr != m_hMenu)
		DestroyMenu(m_hMenu);

	DeleteAllObject();
}

void CEditorLevel::tick()
{
	CLevel::tick();

	/*if (IsTap(KEY::ENTER))
	{
		ChangeLevel(LEVEL_TYPE::START);
	}*/

	if (IsTap(KEY::X))
	{
		ChangeLevel(LEVEL_TYPE::INTRO);
		CEngine::GetInst()->ChangeWindowSize(960, 640);
	}

	if (IsTap(KEY::_1))
		m_eMode = EDITOR_MODE::TILE;
	if (IsTap(KEY::_2))
		m_eMode = EDITOR_MODE::ANINATION;
	if (IsTap(KEY::_3))
		m_eMode = EDITOR_MODE::OBJECT;
	if (IsTap(KEY::_0))
		m_eMode = EDITOR_MODE::NONE;

	update();
}

void CEditorLevel::Enter()
{
	// 메뉴바 생성
	if (nullptr == m_hMenu)
	{
		m_hMenu = LoadMenu(nullptr, MAKEINTRESOURCEW(IDC_CLIENT));
	}
	
	// 메뉴바 추가로 인한 해상도 재 설정
	HWND hWnd = CEngine::GetInst()->GetMainWnd();
	SetMenu(hWnd, m_hMenu);

	// 기존 코드
	//POINT ptResolution = CEngine::GetInst()->GetResolution();
	//CEngine::GetInst()->ChangeWindowSize(ptResolution.x, ptResolution.y);


	CEngine::GetInst()->ChangeWindowSize(1600, 900);

	m_iCreatedMapCount = 0;
	m_vCreatedMapInfo.clear();


	// 초기 오브젝트 설정
	init();
}

void CEditorLevel::Exit()
{
	// 메뉴바 제거
	HWND hWnd = CEngine::GetInst()->GetMainWnd();
	SetMenu(hWnd, nullptr);

	// 메인 윈도우 크기 재조정
	POINT ptResolution = CEngine::GetInst()->GetResolution();
	CEngine::GetInst()->ChangeWindowSize(ptResolution.x, ptResolution.y);

	// 생성된 Map을 0으로 초기화
	m_iCreatedMapCount = 0;

	// 전부 제거
	DeleteAllObject();
}

void CEditorLevel::AddCreatedMap(UINT _xSize, UINT _ySize, int _StartXPos, int _StartYPos, MAP_NAME _MapName)
{
	m_iCreatedMapCount += 1;
	tCreatedTileInfo newone;
	newone.m_iXCount = _xSize;
	newone.m_iYCount = _ySize;
	newone.m_iXStartPos = _StartXPos;
	newone.m_iYStartPos = _StartYPos;
	newone.m_iMapName = (int)_MapName;

	m_vCreatedMapInfo.push_back(newone);
}

void CEditorLevel::CreateColliderType(CObj* _pObj, COLLIDER_TYPE _eType)
{
	if (((CTile*)_pObj)->GetCollider() == nullptr)
	{
		((CTile*)_pObj)->CreateCollider();
		//((CTile*)pCurrentLayer[i])->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
		((CTile*)_pObj)->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));

		((CTile*)_pObj)->GetCollider()->SetOffsetPos(Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2));
		((CTile*)_pObj)->SetColliderUse(true);
		((CTile*)_pObj)->GetCollider()->SetColliderType(_eType);
	}
}

void CEditorLevel::CreateColliderTypeMini(CObj* _pObj, COLLIDER_TYPE _eType)
{
	if (((CTile*)_pObj)->GetCollider() == nullptr)
	{
		((CTile*)_pObj)->CreateCollider();
		//((CTile*)pCurrentLayer[i])->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
		((CTile*)_pObj)->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE/2, (UINT)TILE_SIZE/2));

		((CTile*)_pObj)->GetCollider()->SetOffsetPos(Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2));
		((CTile*)_pObj)->SetColliderUse(true);
		((CTile*)_pObj)->GetCollider()->SetColliderType(_eType);
	}
}

void CEditorLevel::FrontCreateColliderType(CObj* _pObj, COLLIDER_TYPE _eType)
{
	if (((CFrontTile*)_pObj)->GetCollider() == nullptr)
	{
		((CFrontTile*)_pObj)->CreateCollider();
		//((CTile*)pCurrentLayer[i])->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
		((CFrontTile*)_pObj)->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2));

		((CFrontTile*)_pObj)->GetCollider()->SetOffsetPos(Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2));
		((CFrontTile*)_pObj)->SetColliderUse(true);
		((CFrontTile*)_pObj)->GetCollider()->SetColliderType(_eType);
	}
}

void CEditorLevel::update()
{
	switch (m_eMode)
	{
	case EDITOR_MODE::TILE:
		tile_update();
		break;
	case EDITOR_MODE::ANINATION:
		animation_update();
		break;
	case EDITOR_MODE::OBJECT:
		object_update();
		break;
	case EDITOR_MODE::NONE:
		return;
	}
}

void CEditorLevel::tile_update()
{
	if (IsPressed(KEY::LBTN))
	{
		Vec2 vMousePos = CCamera::GetInst()->GetRealPos(MOUSE_POS);
		CLevel* pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
		const vector<CObj*>& pCurrentLayer = (pCurrentLevel->GetLayer(LAYER::TILE));
		const vector<CObj*>& pFrontTileLayer = (pCurrentLevel->GetLayer(LAYER::FRONT_TILE));

		
		for (int i = 0; i < pCurrentLayer.size(); i++)
		{
			int iTileStartX = int(pCurrentLayer[i]->GetPos().x);
			int iTileStartY = int(pCurrentLayer[i]->GetPos().y);
			if (iTileStartX <= vMousePos.x && vMousePos.x <= iTileStartX + TILE_SIZE)
			{
				if (iTileStartY <= vMousePos.y && vMousePos.y <= iTileStartY + TILE_SIZE)
				{
					TILE_TYPE MouseTileType = m_pMouse->GetTileType();

					switch (MouseTileType)
					{
					case TILE_TYPE::COLLIDER:
					{
						if (((CTile*)pCurrentLayer[i])->GetCollider() == nullptr)
						{
							((CTile*)pCurrentLayer[i])->CreateCollider();
							//((CTile*)pCurrentLayer[i])->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
							((CTile*)pCurrentLayer[i])->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE , (UINT)TILE_SIZE ));

							((CTile*)pCurrentLayer[i])->GetCollider()->SetOffsetPos(Vec2((UINT)TILE_SIZE / 2 , (UINT)TILE_SIZE / 2 ));
							((CTile*)pCurrentLayer[i])->SetColliderUse(true);
							((CTile*)pCurrentLayer[i])->GetCollider()->SetColliderType(COLLIDER_TYPE::COLLIDER);
						}
					}
						break;
					case TILE_TYPE::WALL:
					{
						CreateColliderType(pCurrentLayer[i], COLLIDER_TYPE::WALL);
					}
						break;
					case TILE_TYPE::GRASS:
					{
						CreateColliderTypeMini(pCurrentLayer[i], COLLIDER_TYPE::GRASS);
						((CTile*)pCurrentLayer[i])->SetAtlas(m_pMouse->GetTexture());
						((CTile*)pCurrentLayer[i])->SetTextureStartPos(m_pMouse->GetStartPos());

						CFrontTile* FrontTile = new CFrontTile;
						FrontTile->CreateCollider();
						FrontTile->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2));

						FrontTile->GetCollider()->SetOffsetPos(Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2));
						FrontTile->SetColliderUse(true);
						FrontTile->GetCollider()->SetColliderType(COLLIDER_TYPE::GRASS_FRONT);

						//FrontTile->SetAtlas(m_pMouse->GetTexture());
						//FrontTile->SetTextureStartPos(m_pMouse->GetStartPos());
						Instantiate(FrontTile, pCurrentLayer[i]->GetPos(), LAYER::FRONT_TILE);
 
					}
						break;
					case TILE_TYPE::COLLIDER_DELETE:
					{
						if (((CTile*)pCurrentLayer[i])->GetCollider() != nullptr)
						{
							DEL((pCurrentLayer[i])->GetCollider());
							pCurrentLayer[i]->SetColliderNullptr();
							((CTile*)pCurrentLayer[i])->SetColliderUse(false);
						}

					}
						break;
					case TILE_TYPE::LINECOLLIDER:
						break;
					case TILE_TYPE::OBJECT:
					{
						if (((CTile*)pCurrentLayer[i])->GetItemContain() == false)
						{
							Vec2 ItemPos = pCurrentLayer[i]->GetPos() + Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2);
							CItem* NewItem = new CItem;
							NewItem->SetTexture(m_pMouse->GetTexture());
							NewItem->SetTextureStartPos(m_pMouse->GetStartPos());
							Instantiate(NewItem, ItemPos, LAYER::ITEM);
							((CTile*)pCurrentLayer[i])->SetItemContain(true);
							((CTile*)pCurrentLayer[i])->SetItem(NewItem);
						}
					}
						break;
					case TILE_TYPE::FRONT_TILE:
					{
						CFrontTile* FrontTile = new CFrontTile;
						FrontTile->SetAtlas(m_pMouse->GetTexture());
						FrontTile->SetTextureStartPos(m_pMouse->GetStartPos());
						Instantiate(FrontTile, pCurrentLayer[i]->GetPos(), LAYER::FRONT_TILE);
					}
						break;
					case TILE_TYPE::HILL:
					{
						CreateColliderType(pCurrentLayer[i], COLLIDER_TYPE::HILL);
						((CTile*)pCurrentLayer[i])->SetAtlas(m_pMouse->GetTexture());
						((CTile*)pCurrentLayer[i])->SetTextureStartPos(m_pMouse->GetStartPos());
					}
						break;	
					case TILE_TYPE::HILL_RIGHT:
					{
						CreateColliderType(pCurrentLayer[i], COLLIDER_TYPE::HILL_RIGHT);
						((CTile*)pCurrentLayer[i])->SetAtlas(m_pMouse->GetTexture());
						((CTile*)pCurrentLayer[i])->SetTextureStartPos(m_pMouse->GetStartPos());

					}
					break;
					case TILE_TYPE::HILL_LEFT:
					{
						CreateColliderType(pCurrentLayer[i], COLLIDER_TYPE::HILL_LEFT);
						((CTile*)pCurrentLayer[i])->SetAtlas(m_pMouse->GetTexture());
						((CTile*)pCurrentLayer[i])->SetTextureStartPos(m_pMouse->GetStartPos());
					}
					break;
					case TILE_TYPE::HILL_UP:
					{
						CreateColliderType(pCurrentLayer[i], COLLIDER_TYPE::HILL_UP);
						((CTile*)pCurrentLayer[i])->SetAtlas(m_pMouse->GetTexture());
						((CTile*)pCurrentLayer[i])->SetTextureStartPos(m_pMouse->GetStartPos());
					}
					break;
					case TILE_TYPE::HILL_DOWN:
					{
						CreateColliderType(pCurrentLayer[i], COLLIDER_TYPE::HILL_DOWN);
						((CTile*)pCurrentLayer[i])->SetAtlas(m_pMouse->GetTexture());
						((CTile*)pCurrentLayer[i])->SetTextureStartPos(m_pMouse->GetStartPos());
					}
						break;
					case TILE_TYPE::DOCTOR:
					{
						if (((CTile*)pCurrentLayer[i])->GetNPCContain() == false)
						{
							Vec2 NPCPos = pCurrentLayer[i]->GetPos() + Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2);
							CNPC* NewNPC = new CNPC;
							NewNPC->SetTexture(CResMgr::GetInst()->FindTexture(L"DOCTOR"));
							NewNPC->SetNPCType(NPC_TYPE::DOCTOR);
							NewNPC->SetColliderType(COLLIDER_TYPE::DOCTOR);
							Instantiate(NewNPC, NPCPos, LAYER::NPC);
							((CTile*)pCurrentLayer[i])->SetNPCContain(true);
						}

						
					} 
					break;
					case TILE_TYPE::MOM:
					{
						if (((CTile*)pCurrentLayer[i])->GetNPCContain() == false)
						{
							Vec2 NPCPos = pCurrentLayer[i]->GetPos() + Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2);
							CNPC* NewNPC = new CNPC;
							NewNPC->SetTexture(CResMgr::GetInst()->FindTexture(L"MOM"));
							NewNPC->SetNPCType(NPC_TYPE::MOM);
							NewNPC->SetColliderType(COLLIDER_TYPE::MOM);
							Instantiate(NewNPC, NPCPos, LAYER::NPC);
							((CTile*)pCurrentLayer[i])->SetNPCContain(true);
						}
					}
					break;
					case TILE_TYPE::NURSE:
					{
						if (((CTile*)pCurrentLayer[i])->GetNPCContain() == false)
						{
							Vec2 NPCPos = pCurrentLayer[i]->GetPos() + Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2);
							CNPC* NewNPC = new CNPC;
							NewNPC->SetTexture(CResMgr::GetInst()->FindTexture(L"NURSE"));
							NewNPC->SetNPCType(NPC_TYPE::NURSE);
							NewNPC->SetColliderType(COLLIDER_TYPE::NURSE);
							Instantiate(NewNPC, NPCPos, LAYER::NPC);
							((CTile*)pCurrentLayer[i])->SetNPCContain(true);
						}
					}
					break;
					case TILE_TYPE::CASHIER:
					{
						if (((CTile*)pCurrentLayer[i])->GetNPCContain() == false)
						{
							Vec2 NPCPos = pCurrentLayer[i]->GetPos() + Vec2((UINT)TILE_SIZE / 2, (UINT)TILE_SIZE / 2);
							CNPC* NewNPC = new CNPC;
							NewNPC->SetTexture(CResMgr::GetInst()->FindTexture(L"CASHIER"));
							NewNPC->SetNPCType(NPC_TYPE::CASHIER);
							NewNPC->SetColliderType(COLLIDER_TYPE::CASHIER);
							Instantiate(NewNPC, NPCPos, LAYER::NPC);
							((CTile*)pCurrentLayer[i])->SetNPCContain(true);
						}
					}
					break;
					case TILE_TYPE::OBJECT_DELETE:
					{
						if (((CTile*)pCurrentLayer[i])->GetItemContain() == true)
						{
							CItem* ContainedItem = ((CTile*)pCurrentLayer[i])->GetItem();
							((CTile*)pCurrentLayer[i])->SetItem(nullptr);
							ContainedItem->SetDead();
							((CTile*)pCurrentLayer[i])->SetItemContain(false);
						}
					}
						break;
					case TILE_TYPE::PORTAL_START:
					{
						m_vTPPosition[0] = ((CTile*)pCurrentLayer[i]);
					}
						break;
					case TILE_TYPE::PORTAL_DEST:
					{
						if (m_vTPPosition[0] != nullptr)
						{
							m_vTPPosition[1] = ((CTile*)pCurrentLayer[i]);
							CreateColliderType(m_vTPPosition[0], COLLIDER_TYPE::PORTAL_START);
							m_vTPPosition[0]->SetTelePortUse(true);
							m_vTPPosition[0]->SetTP(m_vTPPosition[1]);
							m_vTPPosition[0]->SetTPX(int(m_vTPPosition[1]->GetPos().x ));
							m_vTPPosition[0]->SetTPY(int(m_vTPPosition[1]->GetPos().y ));
							//CreateColliderType(m_vTPPosition[1], COLLIDER_TYPE::PORTAL_DEST);
							m_vTPPosition[0] = nullptr;
							m_vTPPosition[1] = nullptr;
						
						}



					}
						break;
					case TILE_TYPE::NONE:
					{
						((CTile*)pCurrentLayer[i])->SetAtlas(m_pMouse->GetTexture());
						((CTile*)pCurrentLayer[i])->SetTextureStartPos(m_pMouse->GetStartPos());
					}
						break;
					default:
						break;
					}
					break;
				}
			}
		}

	}
}

void CEditorLevel::animation_update()
{
}

void CEditorLevel::object_update()
{
}

void CEditorLevel::SaveTile()
{
	// open a file name
	OPENFILENAME ofn = {};

	wstring strTileFolderPath = CPathMgr::GetInst()->GetContentPath();
	strTileFolderPath += L"tile\\";


	wchar_t szFilePath[256] = {};

	ZeroMemory(&ofn, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = NULL;
	ofn.lpstrFile = szFilePath;
	ofn.lpstrFile[0] = '\0';
	ofn.nMaxFile = 256;
	ofn.lpstrFilter = L"Tile\0*.tile\0ALL\0*.*";
	ofn.nFilterIndex = 1;
	ofn.lpstrFileTitle = NULL;
	ofn.nMaxFileTitle = 0;
	ofn.lpstrInitialDir = strTileFolderPath.c_str();
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	if (false == GetSaveFileName(&ofn))
		return;

	FILE* pFile = nullptr;
	_wfopen_s(&pFile, szFilePath, L"wb");


	// 몇개의 타일맵이 저장되어있는지 저장
	fwrite(&m_iCreatedMapCount, sizeof(int), 1, pFile);

	// 각각의 타일맵에 대한 정보 저장
	for (int i = 0; i < m_iCreatedMapCount; ++i)
	{
		//fwrite(&m_vCreatedMapInfo[i], sizeof(tCreatedTileInfo), 1, pFile);
		fwrite(&m_vCreatedMapInfo[i].m_iXCount, sizeof(UINT), 1, pFile);
		fwrite(&m_vCreatedMapInfo[i].m_iYCount, sizeof(UINT), 1, pFile);
		fwrite(&m_vCreatedMapInfo[i].m_iXStartPos, sizeof(INT), 1, pFile);
		fwrite(&m_vCreatedMapInfo[i].m_iYStartPos, sizeof(INT), 1, pFile);
		fwrite(&m_vCreatedMapInfo[i].m_iMapName, sizeof(INT), 1, pFile);

		
	}

	// 각각의 타일 정보 저장
	const vector<CObj*>& vectile = GetLayer(LAYER::TILE);
	for (size_t i = 0; i < vectile.size(); ++i)
	{
		((CTile*)vectile[i])->Save(pFile);
	}

	const vector<CObj*>& vecFrontTile = GetLayer(LAYER::FRONT_TILE);

	int FrontTileNum = int(vecFrontTile.size());

	fwrite(&FrontTileNum, sizeof(int), 1, pFile);

	for (size_t i = 0; i < vecFrontTile.size(); ++i)
	{
		((CFrontTile*)vecFrontTile[i])->Save(pFile);
	}

	const vector<CObj*>& vecNPC = GetLayer(LAYER::NPC);

	int NPCNum = int(vecNPC.size());

	fwrite(&NPCNum, sizeof(int), 1, pFile);

	for (size_t i = 0; i < vecNPC.size(); ++i)
	{
		((CNPC*)vecNPC[i])->Save(pFile);
	}

	fclose(pFile);
}

void CEditorLevel::LoadTile()
{	

	// open a file name
	OPENFILENAME ofn = {};

	wstring strTileFolderPath = CPathMgr::GetInst()->GetContentPath();
	strTileFolderPath += L"tile\\";

	wchar_t szFilePath[256] = {};

	ZeroMemory(&ofn, sizeof(ofn));
	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = NULL;
	ofn.lpstrFile = szFilePath;
	ofn.lpstrFile[0] = '\0';
	ofn.nMaxFile = 256;
	ofn.lpstrFilter = L"Tile\0*.tile\0ALL\0*.*";
	ofn.nFilterIndex = 1;
	ofn.lpstrFileTitle = NULL;
	ofn.nMaxFileTitle = 0;
	ofn.lpstrInitialDir = strTileFolderPath.c_str();
	ofn.Flags = OFN_PATHMUSTEXIST | OFN_FILEMUSTEXIST;

	if (false == GetOpenFileName(&ofn))
		return;
	
	FILE* pFile = nullptr;
	_wfopen_s(&pFile, szFilePath, L"rb");

	
	
	int MapCount = 0;
	UINT XCount = 0;
	UINT YCount = 0;
	int XStartPos = 0;
	int YStartPos = 0;
	int Map = 0;

	// 총 몇개의 Map을 Load해야 하는지
	fread(&MapCount, sizeof(int), 1, pFile);

	// 각각의 Map에 대한 정보 Load후 Map 생성
	for (int i = 0; i < MapCount; ++i)
	{
		fread(&XCount, sizeof(UINT), 1, pFile);
		fread(&YCount, sizeof(UINT), 1, pFile);
		fread(&XStartPos, sizeof(int), 1, pFile);
		fread(&YStartPos, sizeof(int), 1, pFile);
		fread(&Map, sizeof(int), 1, pFile);

		CreateTile(XCount, YCount, XStartPos, YStartPos, (MAP_NAME)Map);
		AddCreatedMap(XCount, YCount, XStartPos, YStartPos, (MAP_NAME)Map);
	}

	// 배치한 각각의 타일들을 데이터 읽도록
	const vector<CObj*>& vecTile = GetLayer(LAYER::TILE);
	for (size_t i = 0; i < vecTile.size(); ++i)
	{
		((CTile*)vecTile[i])->Load(pFile);
	}

	int FrontTileNum;
	fread(&FrontTileNum, sizeof(int), 1, pFile);

	for (size_t i = 0; i < FrontTileNum; ++i)
	{
		CFrontTile* Front = new CFrontTile;
		Front->Load(pFile);
		Instantiate(Front, Front->GetPos(), LAYER::FRONT_TILE);
	}

	int NPCNum;
	fread(&NPCNum, sizeof(int), 1, pFile);

	for (size_t i = 0; i < NPCNum; ++i)
	{
		CNPC* Npc = new CNPC;
		Npc->Load(pFile);
		Instantiate(Npc, Npc->GetPos(), LAYER::NPC);
	}

	

	fclose(pFile);
}

void CEditorLevel::ChangeButtonTextures(CButton* _pButton)
{
	// 버튼마다 미리 생성해야하는 타일의 종류를 가지고 있음
	m_CurrentButton = _pButton;
	wstring ButtonName = _pButton->GetName();

	CTexture* Texturename = nullptr;
	TILE_TYPE TileType = TILE_TYPE::NONE;

	if (ButtonName == L"EXTERIOR")
	{
		Texturename = CResMgr::GetInst()->FindTexture(L"EXTERIOR");
		TileType = TILE_TYPE::NONE;
	}

	else if (ButtonName == L"INTERIOR")
	{
		Texturename = CResMgr::GetInst()->FindTexture(L"INTERIOR");
		TileType = TILE_TYPE::NONE;
	}

	else if (ButtonName == L"COLLIDERS")
	{
		Texturename = CResMgr::GetInst()->FindTexture(L"Test");
		TileType = TILE_TYPE::COLLIDER;
	}

	else if (ButtonName == L"ITEM_BUTTON")
	{
		Texturename = CResMgr::GetInst()->FindTexture(L"ITEMS");
		TileType = TILE_TYPE::OBJECT;
	}

	else if (ButtonName == L"FRONT_BUTTON")
	{
		Texturename = CResMgr::GetInst()->FindTexture(L"FRONT");
		TileType = TILE_TYPE::FRONT_TILE;
	}

	else if (ButtonName == L"NPC_BUTTON")
	{
		Texturename = CResMgr::GetInst()->FindTexture(L"NPC");
		TileType = TILE_TYPE::NPC;
	}

	m_pCurrentTileTexture = Texturename;

	int MaxTextureRow = m_pCurrentTileTexture->Width() / TILE_SIZE;
	int MaxTextureColumn = m_pCurrentTileTexture->Height() / TILE_SIZE;

	for (int i = 0; i < 30; i++)
	{
		m_TextureChoose[i]->SetIdleTex(Texturename);
		m_TextureChoose[i]->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
		//m_TextureChoose[i]->SetScale(Vec2((UINT)TILE_SIZE, (UINT)TILE_SIZE));
		if (MaxTextureRow < Index[i].first || MaxTextureColumn < Index[i].second)
		{
			m_TextureChoose[i]->SetTileStartPos(0, 0);
		}
		else
		{
			m_TextureChoose[i]->SetTileStartPos(TILE_SIZE * Index[i].first, TILE_SIZE * Index[i].second);
		}
		m_TextureChoose[i]->SetTileType(TileType);
	}

	// 하드코딩이라 나중에 바꿔야함
	if (ButtonName == L"COLLIDERS")
	{
		m_TextureChoose[1]->SetTileType(TILE_TYPE::COLLIDER_DELETE);
		m_TextureChoose[2]->SetTileType(TILE_TYPE::WALL);
		m_TextureChoose[5]->SetTileType(TILE_TYPE::OBJECT_DELETE);
		m_TextureChoose[4]->SetTileType(TILE_TYPE::COLLIDER);
		m_TextureChoose[10]->SetTileType(TILE_TYPE::FRONT_TILE);
		m_TextureChoose[15]->SetTileType(TILE_TYPE::PORTAL_START);
		m_TextureChoose[16]->SetTileType(TILE_TYPE::PORTAL_DEST);
		m_TextureChoose[20]->SetTileType(TILE_TYPE::GRASS);
		m_TextureChoose[23]->SetTileType(TILE_TYPE::HILL_UP);
		m_TextureChoose[24]->SetTileType(TILE_TYPE::HILL_UP);
		m_TextureChoose[25]->SetTileType(TILE_TYPE::HILL_RIGHT);
		m_TextureChoose[26]->SetTileType(TILE_TYPE::HILL_LEFT);
		m_TextureChoose[27]->SetTileType(TILE_TYPE::HILL);
		m_TextureChoose[28]->SetTileType(TILE_TYPE::HILL);
		m_TextureChoose[29]->SetTileType(TILE_TYPE::HILL_UP);
	}

	else if (ButtonName == L"NPC_BUTTON")
	{
		m_TextureChoose[0]->SetTileType(TILE_TYPE::DOCTOR);
		m_TextureChoose[1]->SetTileType(TILE_TYPE::NURSE);
		m_TextureChoose[2]->SetTileType(TILE_TYPE::MOM);
		m_TextureChoose[3]->SetTileType(TILE_TYPE::CASHIER);
	}
}

void CEditorLevel::PlusPageNum()
{
	Index.clear();

	int MaxTextureRow = m_pCurrentTileTexture->Width() / TILE_SIZE;
	int MaxTextureColumn = m_pCurrentTileTexture->Height() / TILE_SIZE;
	int MaxPageNum = (MaxTextureRow / TILE_EDITOR_ROW) * (MaxTextureColumn / TILE_EDITOR_COLUMN);

	int ShowTileXStart = 0;
	int ShowTileYStart = 0;

	if (m_iPageNum + 1 <= MaxPageNum)
	{
		m_iPageNum += 1;
	}
	
	if (m_iPageNum != 0 && m_CurrentButton->GetName() != L"COLLIDERS")
	{
		//ShowTileXStart = (m_iPageNum * TILE_EDITOR_ROW) % MaxTextureRow;
		ShowTileXStart = (m_iPageNum % (MaxTextureRow / TILE_EDITOR_ROW + 1) * TILE_EDITOR_ROW);
		ShowTileYStart = ((m_iPageNum * TILE_EDITOR_ROW) / MaxTextureRow) * TILE_EDITOR_COLUMN;
	}

	else
	{
		ShowTileXStart = 0;
		ShowTileYStart = 0;
	}

	for (int i = ShowTileYStart; i < ShowTileYStart + TILE_EDITOR_COLUMN; ++i)
	{
		for (int j = ShowTileXStart; j < ShowTileXStart + TILE_EDITOR_ROW; ++j)   
		{
			Index.push_back(make_pair(j, i));
		}
	}

	if (m_CurrentButton != nullptr)
		ChangeButtonTextures(m_CurrentButton);
}

void CEditorLevel::MinusPageNum()
{
	Index.clear();

	int MaxTextureRow = m_pCurrentTileTexture->Width() / TILE_SIZE;
	int MaxTextureColumn = m_pCurrentTileTexture->Height() / TILE_SIZE;

	int ShowTileXStart = 0;
	int ShowTileYStart = 0;

	if (m_iPageNum > 0)
	{
		m_iPageNum -= 1;
	}

	if (m_iPageNum != 0 && m_CurrentButton->GetName() != L"COLLIDERS")
	{
		ShowTileXStart = (m_iPageNum * TILE_EDITOR_ROW) % MaxTextureRow;
		ShowTileYStart = ((m_iPageNum * TILE_EDITOR_ROW) / MaxTextureRow) * TILE_EDITOR_COLUMN;
	}

	else
	{
		ShowTileXStart = 0;
		ShowTileYStart = 0;
	}

	for (int i = ShowTileYStart; i < ShowTileYStart + TILE_EDITOR_COLUMN; ++i)
	{
		for (int j = ShowTileXStart; j < ShowTileXStart + TILE_EDITOR_ROW; ++j)
		{
			Index.push_back(make_pair(j, i));
		}
	}

	if (m_CurrentButton != nullptr)
		ChangeButtonTextures(m_CurrentButton);
}

// ======================
// Tile Count Dialog Proc
// ======================
INT_PTR CALLBACK CreateTile(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	UNREFERENCED_PARAMETER(lParam);
	switch (message)
	{
	case WM_INITDIALOG:
		return (INT_PTR)TRUE;

	case WM_COMMAND:

		if (LOWORD(wParam) == IDOK)
		{
			// Edit Control 에 입력된 숫자를 받아온다.
			int iTileXCount = GetDlgItemInt(hDlg, IDC_EDIT1, nullptr, true);
			int iTileYCount = GetDlgItemInt(hDlg, IDC_EDIT2, nullptr, true);
			int iLeftTopX = GetDlgItemInt(hDlg, IDC_EDIT3, nullptr, true);
			int iLeftTopY = GetDlgItemInt(hDlg, IDC_EDIT4, nullptr, true);
			int iMapType = GetDlgItemInt(hDlg, IDC_EDIT5, nullptr, true);

			if (!(iTileXCount && iTileYCount))
			{
				MessageBox(nullptr, L"타일 개수를 지정하세요", L"타일 생성 오류", MB_OK);
	 			return (INT_PTR)TRUE;
			}

			// 지정된 수치로 타일을 새로 생성시킨다.
			CLevel* pCurLevel = CLevelMgr::GetInst()->GetCurLevel();
			pCurLevel->CreateTile(iTileXCount, iTileYCount, iLeftTopX, iLeftTopY, MAP_NAME(iMapType));
			dynamic_cast<CEditorLevel*>(pCurLevel)->AddCreatedMap(iTileXCount, iTileYCount, iLeftTopX, iLeftTopY, MAP_NAME(iMapType));
			

			//각 타일에다가 사용할 아틀라스 이미지와, 이미지 인덱스를 세팅해준다.
			CTexture* pTex = CResMgr::GetInst()->FindTexture(L"Test2");


			int NewTileCount = iTileXCount * iTileYCount;
			const vector<CObj*>& vecTile = pCurLevel->GetLayer(LAYER::TILE);
			
			if (vecTile.size() == (iTileXCount * iTileYCount))
			{
				for (size_t i = 0; i < vecTile.size(); ++i)
				{
					((CTile*)vecTile[i])->SetAtlas(pTex);
				}
			}

			else
			{
				for (size_t i = vecTile.size() - 1; i >= vecTile.size() - NewTileCount; --i)
				{
					((CTile*)vecTile[i])->SetAtlas(pTex);
					//((CTile*)vecTile[i])->SetImgIdx(0);
				}
			}

			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		}

		else if (LOWORD(wParam) == IDCANCEL)
		{
			EndDialog(hDlg, LOWORD(wParam));
			return (INT_PTR)TRUE;
		}

		break;
	}
	return (INT_PTR)FALSE;
}