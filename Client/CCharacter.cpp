#include "pch.h"
#include "CCharacter.h"

#include "CKeyMgr.h"
#include "CTimeMgr.h"
#include "CEventMgr.h"
#include "CPathMgr.h"
#include "CTexture.h"
#include "CTile.h"
 

#include "CCollider.h"
#include "CResMgr.h"
#include "CAnimator.h"
#include "CAnimation.h"
#include "CCamera.h"
#include "CRigidbody.h"
#include "CProbe.h"
#include "CLevel.h"
#include "CLevelMgr.h"
#include "CStartLevel.h"
#include "CSoundMgr.h"
#include "CSound.h"
#include <time.h>
#include <stdlib.h>

CCharacter::CCharacter()
	: m_fSpeed(250.f)
	, m_eCurrentKey(CurrentKey::START)
	, m_vNextPos(0.f, 0.f)
	, m_bIsMoveable(true)
	, m_vPreviousPos(0.f, 0.f)
	, m_eDirection(PlayerDirection::NONE)
	, m_pProbe(nullptr)
	, m_iMoney(5000)
	, m_iBallX(125)
	, m_iBallY(198)
	, m_fBallFallSpeed(200)
	, m_bPokemonSummoned(false)
	, m_bGrassStepped(false)
	
{
	CreateCollider();
	CreateAnimator();
	GetCollider()->SetScale(Vec2((float)TILE_SIZE, (float)TILE_SIZE));

	// StartLevel 설정
	CLevel* pCurLevel = CLevelMgr::GetInst()->GetCurLevel();
	m_pStartLevel = dynamic_cast<CStartLevel*>(pCurLevel);
	
	m_vNextPos = Vec2(32.f, 32.f);

	


	// 리소스 로딩
	CTexture* pIdleFront = CResMgr::GetInst()->LoadTexture(L"MayFront", L"texture\\MayIdle\\MayFront.bmp");
	CTexture* pIdleBack = CResMgr::GetInst()->LoadTexture(L"MayBack", L"texture\\MayIdle\\MayBack.bmp");
	CTexture* pIdleLeft = CResMgr::GetInst()->LoadTexture(L"MayLeft", L"texture\\MayIdle\\MayLeft.bmp");
	CTexture* pIdleRight = CResMgr::GetInst()->LoadTexture(L"MayRight", L"texture\\MayIdle\\MayRight.bmp");

	// Animation 리소스 로딩
	CTexture* pWalkRight = CResMgr::GetInst()->LoadTexture(L"MayWalkRight", L"texture\\MayAnim\\MayRightWalk.bmp");
	CTexture* pWalkLeft = CResMgr::GetInst()->LoadTexture(L"MayWalkLeft", L"texture\\MayAnim\\MayLeftWalk.bmp");
	CTexture* pWalkFront = CResMgr::GetInst()->LoadTexture(L"MayWalkFront", L"texture\\MayAnim\\MayFrontWalk.bmp");
	CTexture* pWalkBack = CResMgr::GetInst()->LoadTexture(L"MayWalkBack", L"texture\\MayAnim\\MayBackWalk.bmp");

	

	// 걷기 모션 생성 (찾아놓은 최적값 speed 300에 Duration 0.12f)
	GetAnimator()->CreateAnimation(L"MAY_WALK_RIGHT", pWalkRight, Vec2(0.f, 0.f), Vec2(64.f, 91.f), Vec2(0.f, -14.f), 3, 0.12f);
	GetAnimator()->CreateAnimation(L"MAY_WALK_LEFT", pWalkLeft, Vec2(0.f, 0.f), Vec2(64.f, 91.f), Vec2(0.f, -14.f), 3, 0.12f);
	GetAnimator()->CreateAnimation(L"MAY_WALK_FRONT", pWalkFront, Vec2(0.f, 0.f), Vec2(64.f, 91.f), Vec2(0.f, -14.f), 3, 0.12f);
	GetAnimator()->CreateAnimation(L"MAY_WALK_BACK", pWalkBack, Vec2(0.f, 0.f), Vec2(64.f, 91.f), Vec2(0.f, -14.f), 3, 0.12f);

	// 가만히 있기 모션 생성
	GetAnimator()->CreateAnimation(L"MAY_IDLE_RIGHT", pIdleRight, Vec2(0.f, 0.f), Vec2(64.f, 91.f), Vec2(0.f, -14.f), 1, 0.3f);
	GetAnimator()->CreateAnimation(L"MAY_IDLE_LEFT", pIdleLeft, Vec2(0.f, 0.f), Vec2(64.f, 91.f), Vec2(0.f, -14.f), 1, 0.3f);
	GetAnimator()->CreateAnimation(L"MAY_IDLE_FRONT", pIdleFront, Vec2(0.f, 0.f), Vec2(64.f, 91.f), Vec2(0.f, -14.f), 1, 0.3f);
	GetAnimator()->CreateAnimation(L"MAY_IDLE_BACK", pIdleBack, Vec2(0.f, 0.f), Vec2(64.f, 91.f), Vec2(0.f, -14.f), 1, 0.3f);


	// 걷기 에니메이션 저장
	GetAnimator()->FindAnimation(L"MAY_WALK_RIGHT")->Save(L"animation\\MAY_WALK_RIGHT.anim");
	GetAnimator()->FindAnimation(L"MAY_WALK_LEFT")->Save(L"animation\\MAY_WALK_LEFT.anim");
	GetAnimator()->FindAnimation(L"MAY_WALK_FRONT")->Save(L"animation\\MAY_WALK_FRONT.anim");
	GetAnimator()->FindAnimation(L"MAY_WALK_BACK")->Save(L"animation\\MAY_WALK_BACK.anim");

	// 걷기 에니메이션 불러오기
	/*GetAnimator()->LoadAnimation(L"animation\\MAY_WALK_RIGHT.anim");
	GetAnimator()->LoadAnimation(L"animation\\MAY_WALK_LEFT.anim");
	GetAnimator()->LoadAnimation(L"animation\\MAY_WALK_FRONT.anim");
	GetAnimator()->LoadAnimation(L"animation\\MAY_WALK_BACK.anim");*/

	//// 가만히 있기 에니메이션 저장
	GetAnimator()->FindAnimation(L"MAY_IDLE_RIGHT")->Save(L"animation\\MAY_IDLE_RIGHT.anim");
	GetAnimator()->FindAnimation(L"MAY_IDLE_LEFT")->Save(L"animation\\MAY_IDLE_LEFT.anim");
	GetAnimator()->FindAnimation(L"MAY_IDLE_FRONT")->Save(L"animation\\MAY_IDLE_FRONT.anim");
	GetAnimator()->FindAnimation(L"MAY_IDLE_BACK")->Save(L"animation\\MAY_IDLE_BACK.anim");

	// 가만히 있기 에니메이션 불러오기
	/*GetAnimator()->LoadAnimation(L"animation\\MAY_IDLE_RIGHT.anim");
	GetAnimator()->LoadAnimation(L"animation\\MAY_IDLE_LEFT.anim");
	GetAnimator()->LoadAnimation(L"animation\\MAY_IDLE_FRONT.anim");
	GetAnimator()->LoadAnimation(L"animation\\MAY_IDLE_BACK.anim");*/


	GetAnimator()->Play(L"MAY_IDLE_FRONT", true);


	// 베틀에 필요한 Texture 세팅
	m_pBattleTex[(UINT)Battle_Texture::IDLE] = CResMgr::GetInst()->FindTexture(L"May_Battle_Idle");
	m_pBattleTex[(UINT)Battle_Texture::Throw_Ready] = CResMgr::GetInst()->FindTexture(L"May_Battle_Throw_Ready");
	m_pBattleTex[(UINT)Battle_Texture::Throw_1] = CResMgr::GetInst()->FindTexture(L"May_Battle_Throw_1");
	m_pBattleTex[(UINT)Battle_Texture::Throw_2] = CResMgr::GetInst()->FindTexture(L"May_Battle_Throw_2");

	// Grass
	m_pOriginalGrassTex = CResMgr::GetInst()->LoadTexture(L"TEST_TEX", L"texture\\TEST.bmp");
	m_vOriginalGrassTexPos = Vec2(0.f, 256.f);

	
}

CCharacter::~CCharacter()
{
}

void CCharacter::tick()
{
	Vec2 CurrentPos = GetPos();
	int CurrentXPos = int(GetPos().x);
	int CurrentYPos = int(GetPos().y);
	m_vCurrentLook = CCamera::GetInst()->GetLook();

	CLevel* m_pCurrentLevel = CLevelMgr::GetInst()->GetCurLevel();
	CStartLevel* pStartLevel = dynamic_cast<CStartLevel*>(m_pCurrentLevel);

	if (pStartLevel->GetCurrentGameState() == GAME_STATE::GAME_PLAY)
	{

		// if 이 ture라면 움직임이 가능한 상태이다
 		if (CurrentXPos % TILE_SIZE == TILE_SIZE / 2 && CurrentYPos % TILE_SIZE == TILE_SIZE / 2)
		{


			if (IsTap(KEY::RIGHT))
			{
				GetAnimator()->Play(L"MAY_IDLE_RIGHT", true);
				m_eDirection = PlayerDirection::RIGHT;
			}

			else if (IsTap(KEY::LEFT))
			{
				GetAnimator()->Play(L"MAY_IDLE_LEFT", true);
				m_eDirection = PlayerDirection::LEFT;
			}

			else if (IsTap(KEY::UP))
			{
				GetAnimator()->Play(L"MAY_IDLE_BACK", true);
				m_eDirection = PlayerDirection::UP;
			}

			else if (IsTap(KEY::DOWN))
			{
				GetAnimator()->Play(L"MAY_IDLE_FRONT", true);
				m_eDirection = PlayerDirection::DOWN;
			}

			else if (IsPressed(KEY::RIGHT))
			{
				if (!m_bIsCollisioned)
					GetAnimator()->Play(L"MAY_WALK_RIGHT", true);
				m_eCurrentKey = CurrentKey::RIGHT;
				m_eDirection = PlayerDirection::RIGHT;
				m_vNextPos = CurrentPos + Vec2((float)TILE_SIZE, 0.f);
				m_vPreviousPos = CurrentPos;  // 수정된 부분
				m_vPreviousLook = m_vCurrentLook; // 수정된 부분
			}

			else if (IsRelease(KEY::RIGHT))
			{
				GetAnimator()->Play(L"MAY_IDLE_RIGHT", true);
				m_eCurrentKey = CurrentKey::NONE;
			}

			else if (IsPressed(KEY::LEFT))
			{
				if (!m_bIsCollisioned)
					GetAnimator()->Play(L"MAY_WALK_LEFT", true);
				m_eCurrentKey = CurrentKey::LEFT;
				m_eDirection = PlayerDirection::LEFT;
				m_vNextPos = CurrentPos - Vec2((float)TILE_SIZE, 0.f);
				m_vPreviousPos = CurrentPos;
				m_vPreviousLook = m_vCurrentLook;
			}

			else if (IsRelease(KEY::LEFT))
			{
				GetAnimator()->Play(L"MAY_IDLE_LEFT", true);
				m_eCurrentKey = CurrentKey::NONE;
			}

			else if (IsPressed(KEY::UP))
			{
				if (!m_bIsCollisioned)
					GetAnimator()->Play(L"MAY_WALK_BACK", true);
				m_eCurrentKey = CurrentKey::UP;
				m_eDirection = PlayerDirection::UP;
				m_vNextPos = CurrentPos - Vec2(0.f, (float)TILE_SIZE);
				m_vPreviousPos = CurrentPos;
				m_vPreviousLook = m_vCurrentLook;
			}

			else if (IsRelease(KEY::UP))
			{
				GetAnimator()->Play(L"MAY_IDLE_BACK", true);
				m_eCurrentKey = CurrentKey::NONE;
			}

			else if (IsPressed(KEY::DOWN))
			{
				if (!m_bIsCollisioned)
					GetAnimator()->Play(L"MAY_WALK_FRONT", true);
				m_eCurrentKey = CurrentKey::DOWN;
				m_eDirection = PlayerDirection::DOWN;
				m_vNextPos = CurrentPos + Vec2(0.f, (float)TILE_SIZE);
				m_vPreviousPos = CurrentPos;
				m_vPreviousLook = m_vCurrentLook;
			}

			else if (IsRelease(KEY::DOWN))
			{
				GetAnimator()->Play(L"MAY_IDLE_FRONT", true);
				m_eCurrentKey = CurrentKey::NONE;
			}

			else if (IsTap(KEY::C))
			{
				switch (m_eDirection)
				{
				case PlayerDirection::LEFT:
				{
					GetProbe()->SetPos(Vec2((float)(CurrentXPos -  TILE_SIZE), (float)CurrentYPos));
				}
				break;
				case PlayerDirection::RIGHT:
				{
					GetProbe()->SetPos(Vec2((float)(CurrentXPos +  TILE_SIZE), (float)CurrentYPos));
				}
				break;
				case PlayerDirection::UP:
				{
					GetProbe()->SetPos(Vec2((float)(CurrentXPos), (float)CurrentYPos - TILE_SIZE));
				}
				break;
				case PlayerDirection::DOWN:
				{
					GetProbe()->SetPos(Vec2((float)(CurrentXPos), (float)CurrentYPos +  TILE_SIZE));
				}
				break;
				case PlayerDirection::NONE:
					break;
				default:
					break;
				}
			}
		}

		

		switch (m_eCurrentKey)
		{
		case CurrentKey::RIGHT:
			if (GetPos().x < m_vNextPos.x)
			{
				SetPos(Vec2(GetPos().x + m_fSpeed * DT, GetPos().y));
				CCamera::GetInst()->SetLook(Vec2(m_vCurrentLook.x + m_fSpeed * DT, m_vCurrentLook.y));
			}
			else
			{
				SetPos(m_vNextPos);
				m_eCurrentKey = CurrentKey::NONE;
				GetAnimator()->Play(L"MAY_IDLE_RIGHT", true);
				m_bGrassStepped = false;
				 
			}
			break;
		case CurrentKey::LEFT:
			if (GetPos().x > m_vNextPos.x)
			{
				SetPos(Vec2(GetPos().x - m_fSpeed * DT, GetPos().y));
				CCamera::GetInst()->SetLook(Vec2(m_vCurrentLook.x - m_fSpeed * DT, m_vCurrentLook.y));
				//m_eDirection = PlayerDirection::LEFT;
			}
			else
			{
				SetPos(m_vNextPos);
				m_eCurrentKey = CurrentKey::NONE;
				GetAnimator()->Play(L"MAY_IDLE_LEFT", true);
				m_bGrassStepped = false;

				 
			}
			break;
		case CurrentKey::DOWN:
			if (GetPos().y < m_vNextPos.y)
			{
				SetPos(Vec2(GetPos().x, GetPos().y + m_fSpeed * DT));
				CCamera::GetInst()->SetLook(Vec2(m_vCurrentLook.x, m_vCurrentLook.y + m_fSpeed * DT));
			}
			else
			{
				SetPos(m_vNextPos);
				m_eCurrentKey = CurrentKey::NONE;
				GetAnimator()->Play(L"MAY_IDLE_FRONT", true);
				m_bGrassStepped = false;

				 
			}
			break;
		case CurrentKey::UP:
			if (GetPos().y > m_vNextPos.y)
			{
				SetPos(Vec2(GetPos().x, GetPos().y - m_fSpeed * DT));
				CCamera::GetInst()->SetLook(Vec2(m_vCurrentLook.x, m_vCurrentLook.y - m_fSpeed * DT));
			}
			else
			{
				SetPos(m_vNextPos);
				m_eCurrentKey = CurrentKey::NONE;
				GetAnimator()->Play(L"MAY_IDLE_BACK", true);
				m_bGrassStepped = false;

				 
			}
			break;
		case CurrentKey::NONE:
		{
			if (m_bIsCollisioned)
				SetPos(m_vPreviousPos);
		}
		break;
		default:
			break;
		}



		m_bIsCollisioned = false;
	}

	CObj::tick();
}

void CCharacter::render(HDC _dc)
{

	/*if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::GAME_PLAY)
	{*/

		CObj::render(_dc);
	/*}*/

	if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::BATTLE)
		{
		CTexture* CurrentTex = m_pBattleTex[m_iCurrentTexNum];
		switch (m_eBattleMoveAttribute)
		{
		case Battle_Move_Attribute::LEFT:
		{
			if (GetPos().x > m_vRenderEndPos.x)
			{
				SetPos(Vec2(GetPos().x - m_fRenderSpeed * DT, GetPos().y));
			}
			else
			{
				SetPos(m_vRenderEndPos);
			}

			TransparentBlt(_dc, (int)(GetPos().x + m_vBattleTexOffset[m_iCurrentTexNum].x), (int)(GetPos().y + m_vBattleTexOffset[m_iCurrentTexNum].y),
				CurrentTex->Width(), CurrentTex->Height(),
				CurrentTex->GetDC(), 0, 0, CurrentTex->Width(), CurrentTex->Height(), RGB(255, 0, 255));
		}
			break;
		case Battle_Move_Attribute::RIGHT:
			break;
		case Battle_Move_Attribute::THROW:
		{
			m_iCurrentTexNum = 1;

			if (GetPos().x > m_vRenderEndPos.x)
			{
				SetPos(Vec2(GetPos().x - m_fRenderSpeed * DT, GetPos().y));

				if (GetPos().x < 20)
					m_iCurrentTexNum = 2;

				if (GetPos().x < -40)
					m_iCurrentTexNum = 3;

				if (GetPos().x < -60)
				{
					CTexture* Pokeball = CResMgr::GetInst()->FindTexture(L"Battle_Ball");

					m_fBallFallSpeed += 600 * DT;
					m_iBallX += int(m_fBallFallSpeed * DT);
					m_iBallY  = int(0.011 * m_iBallX * m_iBallX - 1.885 * m_iBallX + 260.267);

					if (m_iBallY < 410)
					{
						TransparentBlt(_dc, m_iBallX, m_iBallY,
							Pokeball->Width(), Pokeball->Height(),
							Pokeball->GetDC(), 0, 0, Pokeball->Width(), Pokeball->Height(), RGB(255, 0, 255));

						
						////HBITMAP bitmap = CreateCompatibleBitmap(_dc, 48, 48);
						//POINT point[3];
						//point[0] = { 0, 0 }; point[1] = { 48, 0 }; point[2] = { 0, 48 };
						//PlgBlt(_dc, point, Pokeball->GetDC(), m_iBallX, m_iBallY, Pokeball->Width(), Pokeball->Height(), NULL, NULL, NULL);
					}
					else
					{
						if (!m_bPokemonSummoned)
						{
							// Start Level 의  m_bPokemonSummonReady 를 true로 만들어준다.
							GetStartLevel()->SetPokemonSummonReady(true);
							m_bPokemonSummoned = true;
						}

					}
				}
			}
			else
			{
				SetPos(m_vRenderEndPos);
			}

			TransparentBlt(_dc, (int)(GetPos().x + m_vBattleTexOffset[m_iCurrentTexNum].x),  (int)(GetPos().y + m_vBattleTexOffset[m_iCurrentTexNum].y),
				CurrentTex->Width(), CurrentTex->Height(),
				CurrentTex->GetDC(), 0, 0, CurrentTex->Width(), CurrentTex->Height(), RGB(255, 0, 255));

			
		}
		case Battle_Move_Attribute::NONE:
		{
			int a = 0;
			//TransparentBlt(_dc, 0, 0, CurrentTex->Width(), CurrentTex->Height(), CurrentTex->GetDC(), 0, 0, CurrentTex->Width(), CurrentTex->Height(), RGB(255, 0, 255));
		}
		break;
		default:
			break;
		}

		}
}

void CCharacter::BeginOverlap(CCollider* _pOther)
{


	if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::GAME_PLAY)
	{


		if (_pOther->GetColliderType() == COLLIDER_TYPE::COLLIDER)
		{
			Vec2 pos = _pOther->GetFinalPos();

			Vec2 vPos = _pOther->GetFinalPos();

			if ( vPos == Vec2(8160.5f, 7008.5f) || vPos == Vec2(8160.5f, 7584.5f ))
			{
				if (m_bDungeon == false)
				{
					m_bDungeon = true;
					m_bTown = false;
					CSound* pSound = CResMgr::GetInst()->FindSound(L"Dungeon_BGM");
					pSound->SetPosition(1);
					pSound->PlayToBGM(true);
				}
			}

			else if (vPos == Vec2(8096.5f, 7008.5f) || vPos == Vec2(8096.5f, 7584.5f))
			{
				if (m_bTown == false)
				{
					m_bTown = true;
					m_bDungeon = false;
					CSound* pSound = CResMgr::GetInst()->FindSound(L"Town_BGM");
					pSound->SetPosition(0.5);
					pSound->PlayToBGM(true);
				}
			}
		}

		else if (_pOther->GetColliderType() == COLLIDER_TYPE::PORTAL_START)
		{
			//Vec2 OriginalPos = GetPos();
			SetPos(Vec2((float)((CTile*)_pOther->GetOwner())->GetTPX() + 32.f, (float)((CTile*)_pOther->GetOwner())->GetTPY() + 32.f));

			//Vec2 AfterPos = GetPos();
			CCamera::GetInst()->SetLook(GetPos());


			Vec2 Pos = _pOther->GetFinalPos();

			if (_pOther->GetFinalPos() == Vec2(7392.5f, 7776.5f))
			{

				CSound* pSound = CResMgr::GetInst()->FindSound(L"Doctor_BGM");
				pSound->SetPosition(0.5);
				pSound->PlayToBGM(true);

			}
			else if (_pOther->GetFinalPos() == Vec2(12000.5f, 7584.5f) || (_pOther->GetFinalPos() == Vec2(12064.5f, 7584.5f)))
			{
				CSound* pSound = CResMgr::GetInst()->FindSound(L"Town_BGM");
				pSound->SetPosition(0.5);
				pSound->PlayToBGM(true);

			}
			else if (_pOther->GetFinalPos() == Vec2(7776.5f, 7904.5f))
			{
				CSound* pSound = CResMgr::GetInst()->FindSound(L"Mart_BGM");
				pSound->SetPosition(0.5);
				pSound->PlayToBGM(true);

			}
			else if (_pOther->GetFinalPos() == Vec2(11936.5f, 8736.5f) || _pOther->GetFinalPos() == Vec2(12000.5f, 8736.5f))
			{
				CSound* pSound = CResMgr::GetInst()->FindSound(L"Town_BGM");
				pSound->SetPosition(0.5);
				pSound->PlayToBGM(true);

			}
		}

		

		else if (_pOther->GetColliderType() == COLLIDER_TYPE::COLLIDER)
		{
			Vec2 Pos = _pOther->GetFinalPos();

			
		}
	}

	 

	


	
}

void CCharacter::OnOverlap(CCollider* _pOther)
{
	if (GetStartLevel()->GetCurrentGameState() == GAME_STATE::GAME_PLAY)
	{
		if (_pOther->GetColliderType() == COLLIDER_TYPE::WALL)
		{
			SetPos(m_vPreviousPos);
			CCamera::GetInst()->SetLook(m_vPreviousLook);
			m_bIsCollisioned = true;

		}

		else if (_pOther->GetColliderType() == COLLIDER_TYPE::HILL)
		{
			SetPos(m_vPreviousPos);
			CCamera::GetInst()->SetLook(m_vPreviousLook);
			m_bIsCollisioned = true;
		}

		else if (_pOther->GetColliderType() == COLLIDER_TYPE::HILL_RIGHT)
		{
			Vec2 HillPos = _pOther->GetOwner()->GetPos();

			if (m_vPreviousPos.x < HillPos.x || m_vPreviousPos.y < HillPos.y || HillPos.y + 64.f < m_vPreviousPos.y)
			{
				SetPos(m_vPreviousPos);
				CCamera::GetInst()->SetLook(m_vPreviousLook);
				m_bIsCollisioned = true;
			}
		}

		else if (_pOther->GetColliderType() == COLLIDER_TYPE::HILL_LEFT)
		{
			Vec2 HillPos = _pOther->GetOwner()->GetPos();

			if (m_vPreviousPos.x - 32.f > HillPos.x + 64.f || m_vPreviousPos.y < HillPos.y || HillPos.y + 64.f < m_vPreviousPos.y)
			{
				SetPos(m_vPreviousPos);
				CCamera::GetInst()->SetLook(m_vPreviousLook);
				m_bIsCollisioned = true;
			}
		}

		else if (_pOther->GetColliderType() == COLLIDER_TYPE::HILL_UP)
		{
			Vec2 HillPos = _pOther->GetOwner()->GetPos();

			if (m_vPreviousPos.y - 2.f > HillPos.y + 32.f || m_vPreviousPos.x > HillPos.x + 64.f || HillPos.x > m_vPreviousPos.x)
			{

				SetPos(m_vPreviousPos);
				CCamera::GetInst()->SetLook(m_vPreviousLook);
				m_bIsCollisioned = true;

			}

		}
	

	// 작업해야 할 부분
		else if (_pOther->GetColliderType() == COLLIDER_TYPE::GRASS)
		{

			// Grass 변경 
			CTile* GrassTile = dynamic_cast<CTile*>(_pOther->GetOwner());

			//m_pOriginalGrassTex = GrassTile->GetAtlas();
			//m_vOriginalGrassTexPos = GrassTile->GetStartPos();


			GrassTile->SetAtlas(CResMgr::GetInst()->FindTexture(L"Grass_Stepped"));
			GrassTile->SetTextureStartPos(Vec2(0.f, 0.f));
			
			
			
			Vec2 pos = GetPos();

			

			if (((int)pos.x - 32) % 64 == 0 && ((int)pos.y - 32) % 64 == 0 && !m_bGrassStepped)
			{
				srand((unsigned int)time(NULL));
				int RandNum = rand();

				if (RandNum % 10 == 1 || RandNum % 10 == 0 || RandNum % 10 == 2) // 몬스터 출현 빈도를 정할 수 있다.
				{



					if (IsPressed(KEY::DOWN))
					{
						GetAnimator()->Play(L"MAY_IDLE_FRONT", true);
					}
					else if (IsPressed(KEY::UP))
					{
						GetAnimator()->Play(L"MAY_IDLE_BACK", true);
					}
					else if (IsPressed(KEY::RIGHT))
					{
						GetAnimator()->Play(L"MAY_IDLE_RIGHT", true);
					}
					else if (IsPressed(KEY::LEFT))
					{
						GetAnimator()->Play(L"MAY_IDLE_LEFT", true);
					}

					m_eCurrentKey = CurrentKey::NONE;
					m_bGrassStepped = true;


					tEvent NextGameState;
					NextGameState.eType = EVENT_TYPE::CHANGE_GAME_STATE;
					NextGameState.wParam = (DWORD_PTR)GetStartLevel();
					NextGameState.lParam = (DWORD_PTR)GAME_STATE::BATTLE;
					CEventMgr::GetInst()->AddEvent(NextGameState);

					tEvent NextGameStateDetail;
					NextGameStateDetail.eType = EVENT_TYPE::CHANGE_GAME_STATE_DETAIL;
					NextGameStateDetail.wParam = (DWORD_PTR)GetStartLevel();
					NextGameStateDetail.lParam = (DWORD_PTR)GAME_STATE_DETAIL::BATTLE_ENCOUNTER;
					CEventMgr::GetInst()->AddEvent(NextGameStateDetail);
				}

				else
				{
					m_bGrassStepped = true;
				}
			}
		}
	}
}

void CCharacter::EndOverlap(CCollider* _pOther)
{
	if (_pOther->GetColliderType() == COLLIDER_TYPE::GRASS)
	{
		CTile* GrassTile = dynamic_cast<CTile*>(_pOther->GetOwner());

		GrassTile->SetAtlas(m_pOriginalGrassTex);
		GrassTile->SetTextureStartPos(m_vOriginalGrassTexPos);

	}
	

	
}



