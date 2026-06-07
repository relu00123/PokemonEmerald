#include "pch.h"
#include "CStartLevel.h"

#include "CEngine.h"
#include "CCollisionMgr.h"
#include "CCamera.h"

#include "CObj.h"
#include "CPlayer.h"
#include "CMonster.h"
#include "CForce.h"
#include "CPlatform.h"
#include "CCharacter.h"

#include "CResMgr.h"
#include "CKeyMgr.h"
#include "CPathMgr.h"
#include "CAnimation.h"
#include "CAnimator.h"
#include "CBackGround.h"
#include "CSound.h"
#include "CSoundMgr.h"


#include "CTile.h"
#include "CEditorLevel.h"
#include "CFrontTile.h"
#include "CProbe.h"
#include "CNPC.h"
#include "CHUD.h"
#include "CTexture.h"
#include "CPokemon.h"
#include "CInventory.h"
#include "CEventMgr.h"

#include "CWingull.h"
#include "CTreecko.h"
#include "CSlaking.h"
#include "CIllumise.h"
#include "CMinun.h"
#include "CCorphish.h"
#include "CCamerupt.h"
#include "CZangoose.h"
#include "CWailord.h"
#include "CCollider.h"

CStartLevel::CStartLevel()
	: m_eCurrentGameState(GAME_STATE::GAME_PLAY)
	, m_eCurrentDetailGameState(GAME_STATE_DETAIL::NONE)
	, m_bBattle_EncounterFinished(false)
	, m_bBattle_CameraMoved(false)
	, m_bCameraEffect1Used(false)
	, m_bIsEnemyPanelPrinted(false)
	, m_bAppearedPrinted(false)
	, m_bPokemonThrowed(false)
	, m_bIsThrowAble(false)
	, m_bPokemonSummonReady(false)
	, m_bBattle_Main_HUD_Created(false)
	, m_bFaintedPrinted(false)
	, m_bIsExpEarnAble(false)
	, m_bIsBattleEnded(false)
	, m_bEarnedExpPrinted(false)
	, m_bMonsterFallDown(false)
	, m_bMonsterAttackPrinted(false)
	, m_bIsMeAttakAble(false)
	, m_bPlayerAttackPrinted(false)
	, m_bMonsterAttacked(false)
	, m_bVision(false)
{
	
}

CStartLevel::~CStartLevel()
{
}



void CStartLevel::init()
{	
	CEngine::GetInst()->ChangeWindowSize(960, 640);

	Vec2 vResolution = CEngine::GetInst()->GetResolution();
	//CCamera::GetInst()->SetLook(Vec2(vResolution / 2.f) + Vec2(TILE_SIZE * 3.f, TILE_SIZE * 5.f));


	CEngine::GetInst()->SetVision(false);
	 
	float ResolutionX = vResolution.x;
	float ResolutionY = vResolution.y;

	
	
	//LoadMap(L"Powerade.tile");
	//LoadMap(L"Testing1.tile");
	//LoadMap(L"Emergency.tile");
	//LoadMap(L"Lunch.tile");
	//LoadMap(L"Cookie.tile");
	//LoadMap(L"Dinner.tile");
	LoadMap(L"Jang2.tile");



	// Font 로딩
	LoadFont();

	// Inventory Font 로딩
	LoadInventoryFont();

	// 포켓몬 인벤토리에 필요한 Texture Loading
	LoadPokemonInventoryTex();

	// 상점에 필요한 Texture Laoding
	LoadStoreTex();

	// Battle 에 필요한 texture Laoding
	LoadBattleTex();

	// Pokemon Texture Loading
	LoadPokemonTex();

	// 케릭터 인벤토리에 필요한 Texture Loading
	LoadInventoryTex();

	//Item에 필요한 Texture Laoding
	LoadItemTex();

	// 메인 메뉴 생성
	CHUD* MainMenu = new CHUD;
	MainMenu->SetTexture(CResMgr::GetInst()->FindTexture(L"MainMenu"));
	MainMenu->SetPos(Vec2((float)(ResolutionX - MainMenu->GetTexture()->Width()), 0.f));
	MainMenu->AddInitialArrow(Vec2(30.f, 65.f));
	MainMenu->AddArrow(Vec2(30.f, 128.f));
	MainMenu->AddArrow(Vec2(30.f, 191.f));
	MainMenu->AddDelegateFunc(MainMenu, (DELEGATE_HUD)&CHUD::EndMenu);
	MainMenu->AddDelegateFunc(MainMenu, (DELEGATE_HUD)&CHUD::ToPokemonInventory);
	MainMenu->AddDelegateFunc(MainMenu, (DELEGATE_HUD)&CHUD::ToCharInventory);
	MainMenu->SetHUDState(HUD_STATE::MENU);
	MainMenu->SetStartLevel(this);
	Instantiate(MainMenu, MainMenu->GetPos(), LAYER::HUD);

	// 케릭터 인벤토리 생성
	CInventory* CharInventory = new CInventory;
	CharInventory->SetPos(Vec2(0.f, 0.f));
	CharInventory->AddInitialArrow(Vec2(0.f, 0.f));
	CharInventory->AddDelegateFunc(CharInventory, (DELEGATE_HUD)&CInventory::DoNothing);
	CharInventory->AddArrow(Vec2(0.f, 0.f));
	CharInventory->AddArrow(Vec2(0.f, 0.f));
	CharInventory->AddArrow(Vec2(0.f, 0.f));
	CharInventory->AddArrow(Vec2(0.f, 0.f));
	CharInventory->SetHUDState(HUD_STATE::CHARACTER_INVNETORY);
	CharInventory->SetStartLevel(this);
	Instantiate(CharInventory, CharInventory->GetPos(), LAYER::HUD);
	m_pCharInventory = CharInventory;
	

	

	// Pokemon Inventory 초기화
	init_PokemonInventory();

	


	CProbe* Probe = new CProbe;
	//Instantiate(Probe, Vec2(32.f + TILE_SIZE, 32.f + TILE_SIZE), LAYER::PROBE);
	Instantiate(Probe, Vec2(0.f, 0.f), LAYER::PROBE);

	CCharacter* Jiu = new CCharacter;
	Jiu->SetProbe(Probe);
	//Instantiate(Jiu, Vec2(32.f + TILE_SIZE * 10  , 32.f + TILE_SIZE * 12), LAYER::CHARACTER);
	//Instantiate(Jiu, Vec2(32.f + TILE_SIZE * 10  + 6400 + 256, 32.f + TILE_SIZE * 12 + 6400), LAYER::CHARACTER);
	Instantiate(Jiu, Vec2(10272.f, 7008.f), LAYER::CHARACTER);
	m_pMainCharacter = Jiu;

	//CCamera::GetInst()->SetLook(Vec2(32.f + TILE_SIZE * 10, 32.f + TILE_SIZE * 12));
	//CCamera::GetInst()->SetLook(Vec2(32.f + TILE_SIZE *10 + 6400 + 256  , 32.f + TILE_SIZE * 12 + 6400));
	CCamera::GetInst()->SetLook(Vec2(10272.f, 7008.f));




	// 임시로 상대 Pokemon을 정한다. 나중에 케릭터랑 풀숲이랑 Collsion Begin할시 
	// 상대 Pokemon을 정할 수 있도록 해야한다.
	CWingull* Wingull = new CWingull;
	Wingull->SetHPMax(100);
	Wingull->SetCurrentHP(100);
	Wingull->SetLevel(10);
	Instantiate(Wingull, Vec2(0.f, 0.f), LAYER::POKEMON);
	m_pEnemyPokemonBattle = dynamic_cast<CPokemon*>(Wingull);

	// 4마리 적 포켓몬 추가
	EnemyPokemonSetInit();

	/*
	// 임시로 나의 Pokemon을 정한다.
	CTreecko* Treecko = new CTreecko;
	Treecko->SetHPMax(150);
	Treecko->SetCurrentHP(30);
	Treecko->SetLevel(17);
	Treecko->SetEXPMax(100);
	Treecko->SetCurrentEXP(40);
	Instantiate(Treecko, Vec2(0.f, 0.f), LAYER::POKEMON);
	m_pMyPokemonBattle = dynamic_cast<CPokemon*>(Treecko);

	// 수정부분
	Treecko->SetOffset(Vec2(82.f, 174.f));
	Treecko->SetInventoryTexture(L"Treecko_Mini");
	CTexture* Treecko_Mini = CResMgr::GetInst()->FindTexture(L"Treecko_Mini");
	Treecko->GetAnimator()->CreateAnimation(L"Treecko_Mini", Treecko_Mini, Vec2(0.f, 0.f), Vec2(82.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	m_pPokemonInventory->AddPokemon(Treecko);
	*/
	
		
	// Level 의 충돌 설정
	CCollisionMgr::GetInst()->LayerCheck(LAYER::CHARACTER, LAYER::TILE);
	CCollisionMgr::GetInst()->LayerCheck(LAYER::CHARACTER, LAYER::FRONT_TILE);
	CCollisionMgr::GetInst()->LayerCheck(LAYER::PROBE, LAYER::NPC);	

	m_Font = m_InventoryFont;

	//CResMgr::GetInst()->LoadSound(L"Doctor_BGM", L"sound\\DoctorRoom.wav");
	CSound* pSSound = CResMgr::GetInst()->LoadSound(L"Battle_BGM", L"sound\\Battle_BGM.wav");
	CResMgr::GetInst()->LoadSound(L"Doctor_BGM", L"sound\\Doctor_BGM.wav");
	CResMgr::GetInst()->LoadSound(L"Victory_BGM", L"sound\\Victory_BGM.wav");
	CSound* pMSoud = CResMgr::GetInst()->LoadSound(L"Town_BGM", L"sound\\Town_BGM.wav");
	CResMgr::GetInst()->LoadSound(L"Mart_BGM", L"sound\\Mart_BGM.wav");
	CResMgr::GetInst()->LoadSound(L"Dungeon_BGM", L"sound\\Dungeon_BGM.wav");
	CResMgr::GetInst()->LoadSound(L"Tackle_BGM", L"sound\\Tackle_BGM.wav");
	CResMgr::GetInst()->LoadSound(L"Run_Away_BGM", L"sound\\Run_Away_BGM.wav");


	 
	pMSoud->SetPosition(0);
	pMSoud->PlayToBGM(true);
}

void CStartLevel::tick()
{
	CLevel::tick();

	if (m_eCurrentGameState == GAME_STATE::BATTLE)
	{
		BattleTick();
	}

	if (m_eCurrentGameState == GAME_STATE::GAME_PLAY)
	{

		if (IsTap(KEY::Z))
		{
			m_eCurrentGameState = GAME_STATE::MENU;
		}

		else if (IsTap(KEY::Q))
		{
			if (CEngine::GetInst()->GetVision() == false)
			{
				CEngine::GetInst()->SetVision(true);
			}

			else if (CEngine::GetInst()->GetVision() == true)
			{
				CEngine::GetInst()->SetVision(false);
			}

		}
	}
}

void CStartLevel::Enter()
{
	init();
}

void CStartLevel::Exit()
{
	DeleteAllObject();
}

void CStartLevel::LoadFont()
{
	// 사용할 텍스쳐 로딩
	CResMgr::GetInst()->LoadTexture(L"Numbers", L"texture\\Font\\Numbers.bmp");
	CResMgr::GetInst()->LoadTexture(L"CapitalAlphabet", L"texture\\Font\\CapitalAlphabet.bmp");
	CResMgr::GetInst()->LoadTexture(L"SmallAlphabet", L"texture\\Font\\SmallAlphabet.bmp");
	CResMgr::GetInst()->LoadTexture(L"EndButton", L"texture\\Font\\EndButton.bmp");

	CResMgr::GetInst()->CreatePartTexture(L"0", L"Numbers", Vec2(0.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"1", L"Numbers", Vec2(34.f, 0.f), Vec2(17.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"2", L"Numbers", Vec2(61.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"3", L"Numbers", Vec2(92.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"4", L"Numbers", Vec2(122.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"5", L"Numbers", Vec2(153.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"6", L"Numbers", Vec2(183.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"7", L"Numbers", Vec2(214.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"8", L"Numbers", Vec2(244.f, 0.f), Vec2(27.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"9", L"Numbers", Vec2(275.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"!", L"Numbers", Vec2(314.f, 0.f), Vec2(9.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"?", L"Numbers", Vec2(336.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L".", L"Numbers", Vec2(371.f, 0.f), Vec2(13.f, 48.f));

	CResMgr::GetInst()->CreatePartTexture(L" ", L"CapitalAlphabet", Vec2(970.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"A", L"CapitalAlphabet", Vec2(0.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"B", L"CapitalAlphabet", Vec2(37.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"C", L"CapitalAlphabet", Vec2(75.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"D", L"CapitalAlphabet", Vec2(112.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"E", L"CapitalAlphabet", Vec2(149.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"F", L"CapitalAlphabet", Vec2(187.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"G", L"CapitalAlphabet", Vec2(224.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"H", L"CapitalAlphabet", Vec2(261.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"I", L"CapitalAlphabet", Vec2(298.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"J", L"CapitalAlphabet", Vec2(336.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"K", L"CapitalAlphabet", Vec2(373.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"L", L"CapitalAlphabet", Vec2(410.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"M", L"CapitalAlphabet", Vec2(448.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"N", L"CapitalAlphabet", Vec2(485.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"O", L"CapitalAlphabet", Vec2(522.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"P", L"CapitalAlphabet", Vec2(560.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"Q", L"CapitalAlphabet", Vec2(597.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"R", L"CapitalAlphabet", Vec2(634.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"S", L"CapitalAlphabet", Vec2(672.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"T", L"CapitalAlphabet", Vec2(709.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"U", L"CapitalAlphabet", Vec2(746.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"V", L"CapitalAlphabet", Vec2(783.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"W", L"CapitalAlphabet", Vec2(821.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"X", L"CapitalAlphabet", Vec2(858.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"Y", L"CapitalAlphabet", Vec2(895.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"Z", L"CapitalAlphabet", Vec2(933.f, 0.f), Vec2(32.f, 48.f));

	CResMgr::GetInst()->CreatePartTexture(L"a", L"SmallAlphabet", Vec2(0.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"b", L"SmallAlphabet", Vec2(31.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"c", L"SmallAlphabet", Vec2(61.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"d", L"SmallAlphabet", Vec2(92.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"e", L"SmallAlphabet", Vec2(122.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"f", L"SmallAlphabet", Vec2(153.f, 0.f), Vec2(21.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"g", L"SmallAlphabet", Vec2(183.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"h", L"SmallAlphabet", Vec2(214.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"i", L"SmallAlphabet", Vec2(248.f, 0.f), Vec2(9.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"j", L"SmallAlphabet", Vec2(266.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"k", L"SmallAlphabet", Vec2(296.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"l", L"SmallAlphabet", Vec2(327.f, 0.f), Vec2(13.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"m", L"SmallAlphabet", Vec2(349.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"n", L"SmallAlphabet", Vec2(379.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"o", L"SmallAlphabet", Vec2(405.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"p", L"SmallAlphabet", Vec2(436.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"q", L"SmallAlphabet", Vec2(466.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"r", L"SmallAlphabet", Vec2(497.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"s", L"SmallAlphabet", Vec2(523.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"t", L"SmallAlphabet", Vec2(549.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"u", L"SmallAlphabet", Vec2(575.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"v", L"SmallAlphabet", Vec2(606.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"w", L"SmallAlphabet", Vec2(636.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"x", L"SmallAlphabet", Vec2(667.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"y", L"SmallAlphabet", Vec2(697.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"z", L"SmallAlphabet", Vec2(728.f, 0.f), Vec2(26.f, 48.f));

	m_TextFont.insert(make_pair( L'A', L"A"));
	m_TextFont.insert(make_pair( L'B', L"B"));
	m_TextFont.insert(make_pair( L'C', L"C"));
	m_TextFont.insert(make_pair( L'D', L"D"));
	m_TextFont.insert(make_pair( L'E', L"E"));
	m_TextFont.insert(make_pair( L'F', L"F"));
	m_TextFont.insert(make_pair( L'G', L"G"));
	m_TextFont.insert(make_pair( L'H', L"H"));
	m_TextFont.insert(make_pair( L'I', L"I"));
	m_TextFont.insert(make_pair( L'J', L"J"));
	m_TextFont.insert(make_pair( L'K', L"K"));
	m_TextFont.insert(make_pair( L'L', L"L"));
	m_TextFont.insert(make_pair( L'M', L"M"));
	m_TextFont.insert(make_pair( L'N', L"N"));
	m_TextFont.insert(make_pair( L'O', L"O"));
	m_TextFont.insert(make_pair( L'P', L"P"));
	m_TextFont.insert(make_pair( L'Q', L"Q"));
	m_TextFont.insert(make_pair( L'R', L"R"));
	m_TextFont.insert(make_pair( L'S', L"S"));
	m_TextFont.insert(make_pair( L'T', L"T"));
	m_TextFont.insert(make_pair( L'U', L"U"));
	m_TextFont.insert(make_pair( L'V', L"V"));
	m_TextFont.insert(make_pair( L'W', L"W"));
	m_TextFont.insert(make_pair( L'X', L"X"));
	m_TextFont.insert(make_pair( L'Y', L"Y"));
	m_TextFont.insert(make_pair( L'Z', L"Z"));
	m_TextFont.insert(make_pair(L' ', L" "));
	m_TextFont.insert(make_pair(L'!', L"!"));
	m_TextFont.insert(make_pair(L'?', L"?"));
	m_TextFont.insert(make_pair(L'.', L"."));

	m_TextFont.insert(make_pair(L'a', L"a"));
	m_TextFont.insert(make_pair(L'b', L"b"));
	m_TextFont.insert(make_pair(L'c', L"c"));
	m_TextFont.insert(make_pair(L'd', L"d"));
	m_TextFont.insert(make_pair(L'e', L"e"));
	m_TextFont.insert(make_pair(L'f', L"f"));
	m_TextFont.insert(make_pair(L'g', L"g"));
	m_TextFont.insert(make_pair(L'h', L"h"));
	m_TextFont.insert(make_pair(L'i', L"i"));
	m_TextFont.insert(make_pair(L'j', L"j"));
	m_TextFont.insert(make_pair(L'k', L"k"));
	m_TextFont.insert(make_pair(L'l', L"l"));
	m_TextFont.insert(make_pair(L'm', L"m"));
	m_TextFont.insert(make_pair(L'n', L"n"));
	m_TextFont.insert(make_pair(L'o', L"o"));
	m_TextFont.insert(make_pair(L'p', L"p"));
	m_TextFont.insert(make_pair(L'q', L"q"));
	m_TextFont.insert(make_pair(L'r', L"r"));
	m_TextFont.insert(make_pair(L's', L"s"));
	m_TextFont.insert(make_pair(L't', L"t"));
	m_TextFont.insert(make_pair(L'u', L"u"));
	m_TextFont.insert(make_pair(L'v', L"v"));
	m_TextFont.insert(make_pair(L'w', L"w"));
	m_TextFont.insert(make_pair(L'x', L"x"));
	m_TextFont.insert(make_pair(L'y', L"y"));
	m_TextFont.insert(make_pair(L'z', L"z"));

	m_TextFont.insert(make_pair(L'0', L"0"));
	m_TextFont.insert(make_pair(L'1', L"1"));
	m_TextFont.insert(make_pair(L'2', L"2"));
	m_TextFont.insert(make_pair(L'3', L"3"));
	m_TextFont.insert(make_pair(L'4', L"4"));
	m_TextFont.insert(make_pair(L'5', L"5"));
	m_TextFont.insert(make_pair(L'6', L"6"));
	m_TextFont.insert(make_pair(L'7', L"7"));
	m_TextFont.insert(make_pair(L'8', L"8"));
	m_TextFont.insert(make_pair(L'9', L"9"));
		
	// white version upload
	CResMgr::GetInst()->LoadTexture(L"Numbers_White", L"texture\\Font\\Numbers_White.bmp");
	CResMgr::GetInst()->LoadTexture(L"CapitalAlphabet_White", L"texture\\Font\\CapitalAlphabet_White.bmp");
	CResMgr::GetInst()->LoadTexture(L"SmallAlphabet_White", L"texture\\Font\\SmallAlphabet_White.bmp");

	CResMgr::GetInst()->CreatePartTexture(L"White_0", L"Numbers_White", Vec2(0.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_1", L"Numbers_White", Vec2(34.f, 0.f), Vec2(17.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_2", L"Numbers_White", Vec2(61.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_3", L"Numbers_White", Vec2(92.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_4", L"Numbers_White", Vec2(122.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_5", L"Numbers_White", Vec2(153.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_6", L"Numbers_White", Vec2(183.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_7", L"Numbers_White", Vec2(214.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_8", L"Numbers_White", Vec2(244.f, 0.f), Vec2(27.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_9", L"Numbers_White", Vec2(275.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_!", L"Numbers_White", Vec2(314.f, 0.f), Vec2(9.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_?", L"Numbers_White", Vec2(336.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_.", L"Numbers_White", Vec2(371.f, 0.f), Vec2(13.f, 48.f));

	CResMgr::GetInst()->CreatePartTexture(L"White_ ", L"CapitalAlphabet_White", Vec2(970.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_A", L"CapitalAlphabet_White", Vec2(0.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_B", L"CapitalAlphabet_White", Vec2(37.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_C", L"CapitalAlphabet_White", Vec2(75.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_D", L"CapitalAlphabet_White", Vec2(112.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_E", L"CapitalAlphabet_White", Vec2(149.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_F", L"CapitalAlphabet_White", Vec2(187.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_G", L"CapitalAlphabet_White", Vec2(224.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_H", L"CapitalAlphabet_White", Vec2(261.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_I", L"CapitalAlphabet_White", Vec2(298.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_J", L"CapitalAlphabet_White", Vec2(336.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_K", L"CapitalAlphabet_White", Vec2(373.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_L", L"CapitalAlphabet_White", Vec2(410.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_M", L"CapitalAlphabet_White", Vec2(448.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_N", L"CapitalAlphabet_White", Vec2(485.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_O", L"CapitalAlphabet_White", Vec2(522.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_P", L"CapitalAlphabet_White", Vec2(560.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_Q", L"CapitalAlphabet_White", Vec2(597.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_R", L"CapitalAlphabet_White", Vec2(634.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_S", L"CapitalAlphabet_White", Vec2(672.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_T", L"CapitalAlphabet_White", Vec2(709.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_U", L"CapitalAlphabet_White", Vec2(746.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_V", L"CapitalAlphabet_White", Vec2(783.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_W", L"CapitalAlphabet_White", Vec2(821.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_X", L"CapitalAlphabet_White", Vec2(858.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_Y", L"CapitalAlphabet_White", Vec2(895.f, 0.f), Vec2(32.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_Z", L"CapitalAlphabet_White", Vec2(933.f, 0.f), Vec2(32.f, 48.f));

	CResMgr::GetInst()->CreatePartTexture(L"White_a", L"SmallAlphabet_White", Vec2(0.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_b", L"SmallAlphabet_White", Vec2(31.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_c", L"SmallAlphabet_White", Vec2(61.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_d", L"SmallAlphabet_White", Vec2(92.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_e", L"SmallAlphabet_White", Vec2(122.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_f", L"SmallAlphabet_White", Vec2(153.f, 0.f), Vec2(21.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_g", L"SmallAlphabet_White", Vec2(183.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_h", L"SmallAlphabet_White", Vec2(214.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_i", L"SmallAlphabet_White", Vec2(248.f, 0.f), Vec2(9.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_j", L"SmallAlphabet_White", Vec2(266.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_k", L"SmallAlphabet_White", Vec2(296.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_l", L"SmallAlphabet_White", Vec2(327.f, 0.f), Vec2(13.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_m", L"SmallAlphabet_White", Vec2(349.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_n", L"SmallAlphabet_White", Vec2(379.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_o", L"SmallAlphabet_White", Vec2(405.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_p", L"SmallAlphabet_White", Vec2(436.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_q", L"SmallAlphabet_White", Vec2(466.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_r", L"SmallAlphabet_White", Vec2(497.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_s", L"SmallAlphabet_White", Vec2(523.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_t", L"SmallAlphabet_White", Vec2(549.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_u", L"SmallAlphabet_White", Vec2(575.f, 0.f), Vec2(22.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_v", L"SmallAlphabet_White", Vec2(606.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_w", L"SmallAlphabet_White", Vec2(636.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_x", L"SmallAlphabet_White", Vec2(667.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_y", L"SmallAlphabet_White", Vec2(697.f, 0.f), Vec2(26.f, 48.f));
	CResMgr::GetInst()->CreatePartTexture(L"White_z", L"SmallAlphabet_White", Vec2(728.f, 0.f), Vec2(26.f, 48.f));

	m_TextFontWhite.insert(make_pair(L'A', L"White_A"));
	m_TextFontWhite.insert(make_pair(L'B', L"White_B"));
	m_TextFontWhite.insert(make_pair(L'C', L"White_C"));
	m_TextFontWhite.insert(make_pair(L'D', L"White_D"));
	m_TextFontWhite.insert(make_pair(L'E', L"White_E"));
	m_TextFontWhite.insert(make_pair(L'F', L"White_F"));
	m_TextFontWhite.insert(make_pair(L'G', L"White_G"));
	m_TextFontWhite.insert(make_pair(L'H', L"White_H"));
	m_TextFontWhite.insert(make_pair(L'I', L"White_I"));
	m_TextFontWhite.insert(make_pair(L'J', L"White_J"));
	m_TextFontWhite.insert(make_pair(L'K', L"White_K"));
	m_TextFontWhite.insert(make_pair(L'L', L"White_L"));
	m_TextFontWhite.insert(make_pair(L'M', L"White_M"));
	m_TextFontWhite.insert(make_pair(L'N', L"White_N"));
	m_TextFontWhite.insert(make_pair(L'O', L"White_O"));
	m_TextFontWhite.insert(make_pair(L'P', L"White_P"));
	m_TextFontWhite.insert(make_pair(L'Q', L"White_Q"));
	m_TextFontWhite.insert(make_pair(L'R', L"White_R"));
	m_TextFontWhite.insert(make_pair(L'S', L"White_S"));
	m_TextFontWhite.insert(make_pair(L'T', L"White_T"));
	m_TextFontWhite.insert(make_pair(L'U', L"White_U"));
	m_TextFontWhite.insert(make_pair(L'V', L"White_V"));
	m_TextFontWhite.insert(make_pair(L'W', L"White_W"));
	m_TextFontWhite.insert(make_pair(L'X', L"White_X"));
	m_TextFontWhite.insert(make_pair(L'Y', L"White_Y"));
	m_TextFontWhite.insert(make_pair(L'Z', L"White_Z"));
	m_TextFontWhite.insert(make_pair(L' ', L"White_ "));
	m_TextFontWhite.insert(make_pair(L'!', L"White_!"));
	m_TextFontWhite.insert(make_pair(L'?', L"White_?"));
	m_TextFontWhite.insert(make_pair(L'.', L"White_."));

	m_TextFontWhite.insert(make_pair(L'a', L"White_a"));
	m_TextFontWhite.insert(make_pair(L'b', L"White_b"));
	m_TextFontWhite.insert(make_pair(L'c', L"White_c"));
	m_TextFontWhite.insert(make_pair(L'd', L"White_d"));
	m_TextFontWhite.insert(make_pair(L'e', L"White_e"));
	m_TextFontWhite.insert(make_pair(L'f', L"White_f"));
	m_TextFontWhite.insert(make_pair(L'g', L"White_g"));
	m_TextFontWhite.insert(make_pair(L'h', L"White_h"));
	m_TextFontWhite.insert(make_pair(L'i', L"White_i"));
	m_TextFontWhite.insert(make_pair(L'j', L"White_j"));
	m_TextFontWhite.insert(make_pair(L'k', L"White_k"));
	m_TextFontWhite.insert(make_pair(L'l', L"White_l"));
	m_TextFontWhite.insert(make_pair(L'm', L"White_m"));
	m_TextFontWhite.insert(make_pair(L'n', L"White_n"));
	m_TextFontWhite.insert(make_pair(L'o', L"White_o"));
	m_TextFontWhite.insert(make_pair(L'p', L"White_p"));
	m_TextFontWhite.insert(make_pair(L'q', L"White_q"));
	m_TextFontWhite.insert(make_pair(L'r', L"White_r"));
	m_TextFontWhite.insert(make_pair(L's', L"White_s"));
	m_TextFontWhite.insert(make_pair(L't', L"White_t"));
	m_TextFontWhite.insert(make_pair(L'u', L"White_u"));
	m_TextFontWhite.insert(make_pair(L'v', L"White_v"));
	m_TextFontWhite.insert(make_pair(L'w', L"White_w"));
	m_TextFontWhite.insert(make_pair(L'x', L"White_x"));
	m_TextFontWhite.insert(make_pair(L'y', L"White_y"));
	m_TextFontWhite.insert(make_pair(L'z', L"White_z"));

	m_TextFontWhite.insert(make_pair(L'0', L"White_0"));
	m_TextFontWhite.insert(make_pair(L'1', L"White_1"));
	m_TextFontWhite.insert(make_pair(L'2', L"White_2"));
	m_TextFontWhite.insert(make_pair(L'3', L"White_3"));
	m_TextFontWhite.insert(make_pair(L'4', L"White_4"));
	m_TextFontWhite.insert(make_pair(L'5', L"White_5"));
	m_TextFontWhite.insert(make_pair(L'6', L"White_6"));
	m_TextFontWhite.insert(make_pair(L'7', L"White_7"));
	m_TextFontWhite.insert(make_pair(L'8', L"White_8"));
	m_TextFontWhite.insert(make_pair(L'9', L"White_9"));
	 

}

void CStartLevel::LoadInventoryFont()
{
	CResMgr::GetInst()->LoadTexture(L"Inventory_Alp", L"texture\\HUD\\Inventory_Alp.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_Num", L"texture\\HUD\\Inventory_Num.bmp");

	CResMgr::GetInst()->CreatePartTexture(L"Inventory_1", L"Inventory_Num", Vec2(0.f, 0.f), Vec2(16.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_2", L"Inventory_Num", Vec2(28.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_3", L"Inventory_Num", Vec2(56.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_4", L"Inventory_Num", Vec2(84.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_5", L"Inventory_Num", Vec2(112.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_6", L"Inventory_Num", Vec2(0.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_7", L"Inventory_Num", Vec2(28.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_8", L"Inventory_Num", Vec2(56.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_9", L"Inventory_Num", Vec2(84.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_0", L"Inventory_Num", Vec2(112.f, 40.f), Vec2(20.f, 32.f));

	m_InventoryFont.insert(make_pair(L'1', L"Inventory_1"));
	m_InventoryFont.insert(make_pair(L'2', L"Inventory_2"));
	m_InventoryFont.insert(make_pair(L'3', L"Inventory_3"));
	m_InventoryFont.insert(make_pair(L'4', L"Inventory_4"));
	m_InventoryFont.insert(make_pair(L'5', L"Inventory_5"));
	m_InventoryFont.insert(make_pair(L'6', L"Inventory_6"));
	m_InventoryFont.insert(make_pair(L'7', L"Inventory_7"));
	m_InventoryFont.insert(make_pair(L'8', L"Inventory_8"));
	m_InventoryFont.insert(make_pair(L'9', L"Inventory_9"));
	m_InventoryFont.insert(make_pair(L'0', L"Inventory_0"));

	CResMgr::GetInst()->CreatePartTexture(L"Inventory_A", L"Inventory_Alp", Vec2(0.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_B", L"Inventory_Alp", Vec2(28.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_C", L"Inventory_Alp", Vec2(56.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_D", L"Inventory_Alp", Vec2(84.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_E", L"Inventory_Alp", Vec2(112.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_F", L"Inventory_Alp", Vec2(140.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_G", L"Inventory_Alp", Vec2(168.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_H", L"Inventory_Alp", Vec2(196.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_I", L"Inventory_Alp", Vec2(224.f, 0.f), Vec2(16.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_J", L"Inventory_Alp", Vec2(252.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_K", L"Inventory_Alp", Vec2(280.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_L", L"Inventory_Alp", Vec2(308.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_M", L"Inventory_Alp", Vec2(336.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_N", L"Inventory_Alp", Vec2(0.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_O", L"Inventory_Alp", Vec2(28.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_P", L"Inventory_Alp", Vec2(56.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_Q", L"Inventory_Alp", Vec2(84.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_R", L"Inventory_Alp", Vec2(112.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_S", L"Inventory_Alp", Vec2(140.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_T", L"Inventory_Alp", Vec2(168.f, 40.f), Vec2(16.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_U", L"Inventory_Alp", Vec2(196.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_V", L"Inventory_Alp", Vec2(224.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_W", L"Inventory_Alp", Vec2(252.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_X", L"Inventory_Alp", Vec2(280.f, 40.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_Y", L"Inventory_Alp", Vec2(308.f, 40.f), Vec2(16.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Inventory_Z", L"Inventory_Alp", Vec2(336.f, 40.f), Vec2(20.f, 32.f));

	m_InventoryFont.insert(make_pair(L'A', L"Inventory_A"));
	m_InventoryFont.insert(make_pair(L'B', L"Inventory_B"));
	m_InventoryFont.insert(make_pair(L'C', L"Inventory_C"));
	m_InventoryFont.insert(make_pair(L'D', L"Inventory_D"));
	m_InventoryFont.insert(make_pair(L'E', L"Inventory_E"));
	m_InventoryFont.insert(make_pair(L'F', L"Inventory_F"));
	m_InventoryFont.insert(make_pair(L'G', L"Inventory_G"));
	m_InventoryFont.insert(make_pair(L'H', L"Inventory_H"));
	m_InventoryFont.insert(make_pair(L'I', L"Inventory_I"));
	m_InventoryFont.insert(make_pair(L'J', L"Inventory_J"));
	m_InventoryFont.insert(make_pair(L'K', L"Inventory_K"));
	m_InventoryFont.insert(make_pair(L'L', L"Inventory_L"));
	m_InventoryFont.insert(make_pair(L'M', L"Inventory_M"));
	m_InventoryFont.insert(make_pair(L'N', L"Inventory_N"));
	m_InventoryFont.insert(make_pair(L'O', L"Inventory_O"));
	m_InventoryFont.insert(make_pair(L'P', L"Inventory_P"));
	m_InventoryFont.insert(make_pair(L'Q', L"Inventory_Q"));
	m_InventoryFont.insert(make_pair(L'R', L"Inventory_R"));
	m_InventoryFont.insert(make_pair(L'S', L"Inventory_S"));
	m_InventoryFont.insert(make_pair(L'T', L"Inventory_T"));
	m_InventoryFont.insert(make_pair(L'U', L"Inventory_U"));
	m_InventoryFont.insert(make_pair(L'V', L"Inventory_V"));
	m_InventoryFont.insert(make_pair(L'W', L"Inventory_W"));
	m_InventoryFont.insert(make_pair(L'X', L"Inventory_X"));
	m_InventoryFont.insert(make_pair(L'Y', L"Inventory_Y"));
	m_InventoryFont.insert(make_pair(L'Z', L"Inventory_Z"));

}

void CStartLevel::LoadInventoryTex()
{
	CResMgr::GetInst()->LoadTexture(L"Inventory_Texture", L"texture\\Inventory\\Player_Bag.bmp");

	CResMgr::GetInst()->LoadTexture(L"Inventory_Items", L"texture\\Inventory\\Items.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_Berries", L"texture\\Inventory\\Berries.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_KeyItems", L"texture\\Inventory\\KeyItems.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_PokeBalls", L"texture\\Inventory\\PokeBalls.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_TMs&HMs", L"texture\\Inventory\\TMs&HMs.bmp");

	CResMgr::GetInst()->LoadTexture(L"Inventory_Berries_BagTex", L"texture\\Inventory\\Berries_BagTex.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_Items_BagTex", L"texture\\Inventory\\Items_BagTex.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_KeyItems_BagTex", L"texture\\Inventory\\KeyItems_BagTex.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_PokeBalls_BagTex", L"texture\\Inventory\\PokeBalls_BagTex.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_TMs&HMs_BagTex", L"texture\\Inventory\\HMs&HMs_BagTex.bmp");

	CResMgr::GetInst()->LoadTexture(L"Inventory_Current_Tab", L"texture\\Inventory\\Current_Tab.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_Left_Arrow", L"texture\\Inventory\\Left_Arrow.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_Right_Arrow", L"texture\\Inventory\\Right_Arrow.bmp");
}

void CStartLevel::LoadStoreTex()
{
	// 살것인지, 팔것인지, 아무것도 아닌것인지 (첫번째 단계)
	CResMgr::GetInst()->LoadTexture(L"Store_Talk_Panel", L"texture\\Store\\Store_Talk_Panel.bmp");
	 
	// 살 아이템 목록 출력
	CResMgr::GetInst()->LoadTexture(L"Store_Buy_List", L"texture\\Store\\Store_Menu_Panel.bmp");

	// ARrow Magenta
	CResMgr::GetInst()->LoadTexture(L"Arrow_Magenta", L"texture\\Store\\Arrow_Magenta.bmp");

	// Buy_Count_Panel
	CResMgr::GetInst()->LoadTexture(L"Buy_Count_Panel", L"texture\\Store\\Buy_Count_Panel.bmp");

	// YES_NO
	CResMgr::GetInst()->LoadTexture(L"YES_NO", L"texture\\Store\\YES_NO.bmp");


}

void CStartLevel::LoadItemTex()
{
	// 아이템 이미지
	CResMgr::GetInst()->LoadTexture(L"Inventory_HP_Potion", L"texture\\Inven_Item\\Inventory_HP_Potion.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_Monster_Ball", L"texture\\Inven_Item\\Inventory_Monster_Ball.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_Super_Ball", L"texture\\Inven_Item\\Inventory_Super_Ball.bmp");

	// 설명 부분
	CResMgr::GetInst()->LoadTexture(L"Super_Ball_Describe", L"texture\\Inven_Item\\Super_Ball_Describe.bmp");
	CResMgr::GetInst()->LoadTexture(L"Monster_Ball_Describe", L"texture\\Inven_Item\\Monster_Ball_Describe.bmp");
	CResMgr::GetInst()->LoadTexture(L"HP_Potion_Descibe", L"texture\\Inven_Item\\HP_Potion_Describe.bmp");

}

void CStartLevel::LoadPokemonTex()
{
	CResMgr::GetInst()->LoadTexture(L"Wingull_Normal", L"texture\\Pockemon\\Wingull_Normal.bmp");
	CResMgr::GetInst()->LoadTexture(L"Camerupt_Normal", L"texture\\Pockemon\\Camerupt_Normal.bmp");
	CResMgr::GetInst()->LoadTexture(L"Zangoose_Normal", L"texture\\Pockemon\\Zangoose_Normal.bmp");
	CResMgr::GetInst()->LoadTexture(L"Wailord_Normal", L"texture\\Pockemon\\Wailord_Normal.bmp");
	
	CResMgr::GetInst()->LoadTexture(L"Wingull_Roar", L"texture\\Pockemon\\Wingull_Roar.bmp");
	CResMgr::GetInst()->LoadTexture(L"Treecko_Normal_Mine", L"texture\\Pockemon\\Treecko_Normal_Mine.bmp");
	CResMgr::GetInst()->LoadTexture(L"Wingull_Normal_Mine", L"texture\\Pockemon\\Wingull_Normal_Mine.bmp");
	CResMgr::GetInst()->LoadTexture(L"Slaking_Normal_Mine", L"texture\\Pockemon\\Slaking_Normal_Mine.bmp");
	CResMgr::GetInst()->LoadTexture(L"Illumise_Normal_Mine", L"texture\\Pockemon\\Illumise_Normal_Mine.bmp");
	CResMgr::GetInst()->LoadTexture(L"Minun_Normal_Mine", L"texture\\Pockemon\\Minun_Normal_Mine.bmp");
	CResMgr::GetInst()->LoadTexture(L"Corphish_Normal_Mine", L"texture\\Pockemon\\Corphish_Normal_Mine.bmp");
}

void CStartLevel::LoadBattleTex()
{
	// Grass
	CResMgr::GetInst()->LoadTexture(L"Grass_Stepped", L"texture\\Grass_Stepped.bmp");
	//CResMgr::GetInst()->LoadTexture(L"Grass_Animation_Tex", L"texture\\Grass_Animation.bmp");
	CResMgr::GetInst()->LoadTexture(L"Magenta_Tile", L"texture\\Magenta_Tile.bmp");
	


	CResMgr::GetInst()->LoadTexture(L"Battle_Ground", L"texture\\Battle\\Battle_Ground.bmp");
	CResMgr::GetInst()->LoadTexture(L"Back_Ground_Enemy", L"texture\\Battle\\Back_Ground_Enemy.bmp");
	CResMgr::GetInst()->LoadTexture(L"Back_Ground_Mine", L"texture\\Battle\\Back_Ground_Mine.bmp");
	CResMgr::GetInst()->LoadTexture(L"Battle_Blind", L"texture\\Battle\\Battle_Blind.bmp");
	CResMgr::GetInst()->LoadTexture(L"Battle_Grass", L"texture\\Battle\\Grass.bmp");
	CResMgr::GetInst()->LoadTexture(L"Battle_Skill_Panel", L"texture\\Battle\\Skill_List.bmp");

	// May PokeBall Tex
	CResMgr::GetInst()->LoadTexture(L"Battle_Ball", L"texture\\Battle\\Battle_Ball.bmp");

	
	// May Battle Tex
	CResMgr::GetInst()->LoadTexture(L"May_Battle_Idle", L"texture\\Battle\\May_Battle_Idle.bmp");
	CResMgr::GetInst()->LoadTexture(L"May_Battle_Throw_Ready", L"texture\\Battle\\May_Battle_Throw_Ready.bmp");
	CResMgr::GetInst()->LoadTexture(L"May_Battle_Throw_1", L"texture\\Battle\\May_Battle_Throw_1.bmp");
	CResMgr::GetInst()->LoadTexture(L"May_Battle_Throw_2", L"texture\\Battle\\May_Battle_Throw_2.bmp");

	// Health Bar
	CResMgr::GetInst()->LoadTexture(L"Battle_Health_Green", L"texture\\Battle\\Health_Bar_Green.bmp");
	CResMgr::GetInst()->LoadTexture(L"Battle_Health_Yellow", L"texture\\Battle\\Health_Bar_Yellow.bmp");
	CResMgr::GetInst()->LoadTexture(L"Battle_Health_Red", L"texture\\Battle\\Health_Bar_Red.bmp");

	// Health Panel
	CResMgr::GetInst()->LoadTexture(L"Battle_My_Health_Panel", L"texture\\Battle\\Health_My_Pokemon.bmp");
	CResMgr::GetInst()->LoadTexture(L"Battle_Enemy_Health_Panel", L"texture\\Battle\\Health_Enemy_Pokemon.bmp");

	// Exp Bar
	CResMgr::GetInst()->LoadTexture(L"Battle_Exp", L"texture\\Battle\\Exp.bmp");
	 
	CResMgr::GetInst()->LoadTexture(L"Battle_Choose_What_To_Do", L"texture\\Battle\\Battle_Choose_What_To_Do");

	 
	// Text Panel
	CResMgr::GetInst()->LoadTexture(L"Battle_Text_Panel", L"texture\\Battle\\Battle_Text.bmp");

	CResMgr::GetInst()->LoadTexture(L"Battle_What_To_Do_Choose_Panel", L"texture\\Battle\\Battle_What_To_Do_Choose_Panel.bmp");

	// Battle Alphabet Loading
	CResMgr::GetInst()->LoadTexture(L"Battle_Number", L"texture\\Battle\\Battle_Number.bmp");
	CResMgr::GetInst()->LoadTexture(L"Battle_Alphabet", L"texture\\Battle\\Battle_Alphabet.bmp");

	CResMgr::GetInst()->CreatePartTexture(L"Battle_0", L"Battle_Number", Vec2(0.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_1", L"Battle_Number", Vec2(32.f, 0.f), Vec2(16.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_2", L"Battle_Number", Vec2(56.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_3", L"Battle_Number", Vec2(84.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_4", L"Battle_Number", Vec2(112.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_5", L"Battle_Number", Vec2(140.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_6", L"Battle_Number", Vec2(168.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_7", L"Battle_Number", Vec2(196.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_8", L"Battle_Number", Vec2(224.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_9", L"Battle_Number", Vec2(252.f, 0.f), Vec2(20.f, 32.f));

	m_BattleFont.insert(make_pair(L'1', L"Battle_1"));
	m_BattleFont.insert(make_pair(L'2', L"Battle_2"));
	m_BattleFont.insert(make_pair(L'3', L"Battle_3"));
	m_BattleFont.insert(make_pair(L'4', L"Battle_4"));
	m_BattleFont.insert(make_pair(L'5', L"Battle_5"));
	m_BattleFont.insert(make_pair(L'6', L"Battle_6"));
	m_BattleFont.insert(make_pair(L'7', L"Battle_7"));
	m_BattleFont.insert(make_pair(L'8', L"Battle_8"));
	m_BattleFont.insert(make_pair(L'9', L"Battle_9"));
	m_BattleFont.insert(make_pair(L'0', L"Battle_0"));

	CResMgr::GetInst()->CreatePartTexture(L"Battle_A", L"Battle_Alphabet", Vec2(0.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_B", L"Battle_Alphabet", Vec2(28.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_C", L"Battle_Alphabet", Vec2(56.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_D", L"Battle_Alphabet", Vec2(84.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_E", L"Battle_Alphabet", Vec2(112.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_F", L"Battle_Alphabet", Vec2(140.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_G", L"Battle_Alphabet", Vec2(168.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_H", L"Battle_Alphabet", Vec2(196.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_I", L"Battle_Alphabet", Vec2(224.f, 0.f), Vec2(16.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_J", L"Battle_Alphabet", Vec2(248.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_K", L"Battle_Alphabet", Vec2(276.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_L", L"Battle_Alphabet", Vec2(304.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_M", L"Battle_Alphabet", Vec2(332.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_N", L"Battle_Alphabet", Vec2(360.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_O", L"Battle_Alphabet", Vec2(388.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_P", L"Battle_Alphabet", Vec2(416.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_Q", L"Battle_Alphabet", Vec2(444.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_R", L"Battle_Alphabet", Vec2(472.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_S", L"Battle_Alphabet", Vec2(500.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_T", L"Battle_Alphabet", Vec2(528.f, 0.f), Vec2(16.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_U", L"Battle_Alphabet", Vec2(552.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_V", L"Battle_Alphabet", Vec2(580.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_W", L"Battle_Alphabet", Vec2(608.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_X", L"Battle_Alphabet", Vec2(636.f, 0.f), Vec2(20.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_Y", L"Battle_Alphabet", Vec2(664.f, 0.f), Vec2(16.f, 32.f));
	CResMgr::GetInst()->CreatePartTexture(L"Battle_Z", L"Battle_Alphabet", Vec2(688.f, 0.f), Vec2(20.f, 32.f));

	m_BattleFont.insert(make_pair(L'A', L"Battle_A"));
	m_BattleFont.insert(make_pair(L'B', L"Battle_B"));
	m_BattleFont.insert(make_pair(L'C', L"Battle_C"));
	m_BattleFont.insert(make_pair(L'D', L"Battle_D"));
	m_BattleFont.insert(make_pair(L'E', L"Battle_E"));
	m_BattleFont.insert(make_pair(L'F', L"Battle_F"));
	m_BattleFont.insert(make_pair(L'G', L"Battle_G"));
	m_BattleFont.insert(make_pair(L'H', L"Battle_H"));
	m_BattleFont.insert(make_pair(L'I', L"Battle_I"));
	m_BattleFont.insert(make_pair(L'J', L"Battle_J"));
	m_BattleFont.insert(make_pair(L'K', L"Battle_K"));
	m_BattleFont.insert(make_pair(L'L', L"Battle_L"));
	m_BattleFont.insert(make_pair(L'M', L"Battle_M"));
	m_BattleFont.insert(make_pair(L'N', L"Battle_N"));
	m_BattleFont.insert(make_pair(L'O', L"Battle_O"));
	m_BattleFont.insert(make_pair(L'P', L"Battle_P"));
	m_BattleFont.insert(make_pair(L'Q', L"Battle_Q"));
	m_BattleFont.insert(make_pair(L'R', L"Battle_R"));
	m_BattleFont.insert(make_pair(L'S', L"Battle_S"));
	m_BattleFont.insert(make_pair(L'T', L"Battle_T"));
	m_BattleFont.insert(make_pair(L'U', L"Battle_U"));
	m_BattleFont.insert(make_pair(L'V', L"Battle_V"));
	m_BattleFont.insert(make_pair(L'W', L"Battle_W"));
	m_BattleFont.insert(make_pair(L'X', L"Battle_X"));
	m_BattleFont.insert(make_pair(L'Y', L"Battle_Y"));
	m_BattleFont.insert(make_pair(L'Z', L"Battle_Z"));





	
}

void CStartLevel::LoadPokemonInventoryTex()
{
	CResMgr::GetInst()->LoadTexture(L"MainPokemonFocus", L"texture\\HUD\\MainPokemonFocus.bmp");
	CResMgr::GetInst()->LoadTexture(L"Pokemon_Inventory_Exit", L"texture\\HUD\\Pokemon_Inventory_Exit.bmp");
	CResMgr::GetInst()->LoadTexture(L"SparePokemon", L"texture\\HUD\\SparePokemon.bmp");
	CResMgr::GetInst()->LoadTexture(L"SparePokemonFocus", L"texture\\HUD\\SparePokemonFocus.bmp");
	CResMgr::GetInst()->LoadTexture(L"ClosedMonsterBall", L"texture\\HUD\\ClosedMonsterBall.bmp");
	CResMgr::GetInst()->LoadTexture(L"OpenedMonsterBall", L"texture\\HUD\\OpenedMonsterBall.bmp");
	CResMgr::GetInst()->LoadTexture(L"Treecko_Mini", L"texture\\Pockemon\\Treecko_Mini.bmp");
	CResMgr::GetInst()->LoadTexture(L"Wingull_Mini", L"texture\\Pockemon\\Wingull_Mini.bmp");
	CResMgr::GetInst()->LoadTexture(L"Corphish_Mini", L"texture\\Pockemon\\Corphish_Mini.bmp");
	CResMgr::GetInst()->LoadTexture(L"Illumise_Mini", L"texture\\Pockemon\\Illumise_Mini.bmp");
	CResMgr::GetInst()->LoadTexture(L"Slaking_Mini", L"texture\\Pockemon\\Slaking_Mini.bmp");
	CResMgr::GetInst()->LoadTexture(L"Minun_Mini", L"texture\\Pockemon\\Minun_Mini.bmp");
	CResMgr::GetInst()->LoadTexture(L"Inventory_Health", L"texture\\HUD\\Inventory_Health.bmp");
	CResMgr::GetInst()->LoadTexture(L"Level_Font", L"texture\\HUD\\Level_Font.bmp");
	CResMgr::GetInst()->LoadTexture(L"Where_To_Move_Panel", L"texture\\HUD\\Where_To_Move_Panel.bmp");
	CResMgr::GetInst()->LoadTexture(L"Choose_Pokemon_Panel", L"texture\\HUD\\Choose_Pokemon_Panel.bmp");
	CResMgr::GetInst()->LoadTexture(L"What_To_Do_Panel", L"texture\\HUD\\What_To_Do_Panel.bmp");
	CResMgr::GetInst()->LoadTexture(L"What_To_Do_Choose_Panel", L"texture\\HUD\\What_To_Do_Choose_Panel.bmp");
	CResMgr::GetInst()->LoadTexture(L"ChangePokemon", L"texture\\HUD\\ChangePokemon.bmp");
	CResMgr::GetInst()->LoadTexture(L"ChangePokemonFocus", L"texture\\HUD\\ChangePokemonFocus.bmp");
	CResMgr::GetInst()->LoadTexture(L"MainChangePokemon", L"texture\\HUD\\MainChangePokemon.bmp");
	CResMgr::GetInst()->LoadTexture(L"MainChangePokemonFocus", L"texture\\HUD\\MainChangePokemonFocus.bmp");

	

	int a = 0;
}

void CStartLevel::init_PokemonInventory()
{
	CHUD* PokemonInventory = new CHUD;
	m_pPokemonInventory = PokemonInventory;
	PokemonInventory->SetName(L"PokemonInventory");
	PokemonInventory->SetTexture(CResMgr::GetInst()->LoadTexture(L"PokemonInventory", L"texture\\HUD\\PokemonInventory.bmp"));
	PokemonInventory->SetPos(Vec2(0.f, 0.f));
	PokemonInventory->AddInitialArrow(Vec2(42.f, 104.f));
	PokemonInventory->AddArrow(Vec2(749.f, 544.f));
	PokemonInventory->AddDelegateFunc(PokemonInventory, (DELEGATE_HUD)&CHUD::ChoosedPockemon);
	PokemonInventory->AddDelegateFunc(PokemonInventory, (DELEGATE_HUD)&CHUD::ToMainMenu);
	PokemonInventory->SetStartLevel(this);

	PokemonInventory->SetHUDState(HUD_STATE::POKEMON_INVENTORY);
	Instantiate(PokemonInventory, PokemonInventory->GetPos(), LAYER::HUD);

	PokemonInventory->AddArrow(Vec2(384.f, 36.f));
	PokemonInventory->AddDelegateFunc(PokemonInventory, (DELEGATE_HUD)&CHUD::ChoosedPockemon);
	PokemonInventory->SwapNextSelect(1, 2);

	
	
	// 임시로 나의 Pokemon을 정한다.
	CTreecko* Treecko = new CTreecko;
	Treecko->SetHPMax(150);
	Treecko->SetCurrentHP(150);
	Treecko->SetLevel(17);
	Treecko->SetEXPMax(100);
	Treecko->SetCurrentEXP(40);
	Instantiate(Treecko, Vec2(0.f, 0.f), LAYER::POKEMON);
	m_pMyPokemonBattle = dynamic_cast<CPokemon*>(Treecko);

	// 수정부분
	Treecko->SetOffset(Vec2(82.f, 174.f));
	Treecko->SetInventoryTexture(L"Treecko_Mini");
	CTexture* Treecko_Mini = CResMgr::GetInst()->FindTexture(L"Treecko_Mini");
	Treecko->GetAnimator()->CreateAnimation(L"Treecko_Mini", Treecko_Mini, Vec2(0.f, 0.f), Vec2(82.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	m_pPokemonInventory->AddPokemon(Treecko);


	// 테스트용 포켓몬 생성
	/*	CPokemon* Treecko = new CPokemon;
		Treecko->SetName(L"TREECKO");
	CTexture* Treecko_Mini = CResMgr::GetInst()->FindTexture(L"Treecko_Mini");
	Treecko->Create_Pokemon(L"Treecko_Mini", nullptr, 100, 10, Vec2(0.f, 0.f), Vec2(82.f, 174.f));
	Treecko->GetAnimator()->CreateAnimation(L"Treecko_Mini", Treecko_Mini, Vec2(0.f, 0.f), Vec2(82.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	PokemonInventory->AddPokemon(Treecko);*/

	/*CPokemon* Wingull = new CPokemon;
	Wingull->SetName(L"WINGULL");
	CTexture* Wingull_Mini = CResMgr::GetInst()->FindTexture(L"Wingull_Mini");
	Wingull->Create_Pokemon(L"Wingull_Mini", nullptr, 70, 15, Vec2(0.f, 0.f), Vec2(383.f, 66.f));
	Wingull->GetAnimator()->CreateAnimation(L"Wingull_Mini", Wingull_Mini, Vec2(0.f, 0.f), Vec2(102.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	PokemonInventory->AddPokemon(Wingull);*/

	CWingull* Wingull = new CWingull;
	Wingull->SetHPMax(100);
	Wingull->SetCurrentHP(100);
	Wingull->SetLevel(15);
	Wingull->SetEXPMax(100);
	Wingull->SetCurrentEXP(80);
	Wingull->SetPokemonOffset(Vec2(0.f, 33.f));
	Instantiate(Wingull, Vec2(0.f, 0.f), LAYER::POKEMON);

	// 수정부분
	Wingull->SetOffset(Vec2(383.f, 66.f));
	Wingull->SetInventoryTexture(L"Wingull_Mini");
	CTexture* Wingull_Mini = CResMgr::GetInst()->FindTexture(L"Wingull_Mini");
	Wingull->GetAnimator()->CreateAnimation(L"Wingull_Mini", Wingull_Mini, Vec2(0.f, 0.f), Vec2(102.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	PokemonInventory->AddPokemon(Wingull);

	//Cheat();
	



}

void CStartLevel::EnemyPokemonSetInit()
{
	CWingull* Wingull = new CWingull;
	Wingull->SetHPMax(100);
	Wingull->SetCurrentHP(100);
	Wingull->SetLevel(10);
	Instantiate(Wingull, Vec2(0.f, 0.f), LAYER::POKEMON);
	m_pEnemyPokemonSet[0] = dynamic_cast<CPokemon*>(Wingull);

	CCamerupt* Camerupt = new CCamerupt;
	Camerupt->SetHPMax(130);
	Camerupt->SetCurrentHP(130);
	Camerupt->SetLevel(17);
	Camerupt->SetPokemonOffset(Vec2(0.f, 75.f));
	Instantiate(Camerupt, Vec2(0.f, 0.f), LAYER::POKEMON);
	m_pEnemyPokemonSet[1] = dynamic_cast<CPokemon*>(Camerupt);

	CZangoose* Zangoose = new CZangoose;
	Zangoose->SetHPMax(120);
	Zangoose->SetCurrentHP(120);
	Zangoose->SetLevel(15);
	Zangoose->SetPokemonOffset(Vec2(0.f, 60.f));
	Instantiate(Zangoose, Vec2(0.f, 0.f), LAYER::POKEMON);
	m_pEnemyPokemonSet[2] = dynamic_cast<CPokemon*>(Zangoose);

	CWailord* Wailord = new CWailord;
	Wailord->SetHPMax(200);
	Wailord->SetCurrentHP(200);
	Wailord->SetLevel(20);
	Instantiate(Wailord, Vec2(0.f, 0.f), LAYER::POKEMON);
	m_pEnemyPokemonSet[3] = dynamic_cast<CPokemon*>(Wailord);

}

void CStartLevel::Cheat()
{
	m_pPokemonInventory->AddArrow(Vec2(384.f, 133.f));
	m_pPokemonInventory->AddDelegateFunc(m_pPokemonInventory, (DELEGATE_HUD)&CHUD::ChoosedPockemon);
	m_pPokemonInventory->SwapNextSelect(2, 3);

	m_pPokemonInventory->AddArrow(Vec2(384.f, 231.f));
	m_pPokemonInventory->AddDelegateFunc(m_pPokemonInventory, (DELEGATE_HUD)&CHUD::ChoosedPockemon);
	m_pPokemonInventory->SwapNextSelect(3, 4);

	m_pPokemonInventory->AddArrow(Vec2(384.f, 327.f));
	m_pPokemonInventory->AddDelegateFunc(m_pPokemonInventory, (DELEGATE_HUD)&CHUD::ChoosedPockemon);
	m_pPokemonInventory->SwapNextSelect(4, 5);

	m_pPokemonInventory->AddArrow(Vec2(384.f, 424.f));
	m_pPokemonInventory->AddDelegateFunc(m_pPokemonInventory, (DELEGATE_HUD)&CHUD::ChoosedPockemon);
	m_pPokemonInventory->SwapNextSelect(5, 6);



	/*CPokemon* Corphish = new CPokemon;
	Corphish->SetName(L"CORPHISH");
	CTexture* Corphish_Mini = CResMgr::GetInst()->FindTexture(L"Corphish_Mini");
	Corphish->Create_Pokemon(L"Corphish_Mini", nullptr, 80, 25, Vec2(0.f, 0.f), Vec2(383.f, 163.f));
	Corphish->GetAnimator()->CreateAnimation(L"Corphish_Mini", Corphish_Mini, Vec2(0.f, 0.f), Vec2(97.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	m_pPokemonInventory->AddPokemon(Corphish);*/



	CCorphish* Corphish = new CCorphish;
	Corphish->SetHPMax(200);
	Corphish->SetCurrentHP(200);
	Corphish->SetLevel(20);
	Corphish->SetEXPMax(100);
	Corphish->SetCurrentEXP(60);
	Corphish->SetPokemonOffset(Vec2(0.f, 5.f));
	Instantiate(Corphish, Vec2(0.f, 0.f), LAYER::POKEMON);
 

	// 수정부분
	Corphish->SetOffset(Vec2(383.f, 163.f));
	Corphish->SetInventoryTexture(L"Corphish_Mini");
	CTexture* Corphish_Mini = CResMgr::GetInst()->FindTexture(L"Corphish_Mini");
	Corphish->GetAnimator()->CreateAnimation(L"Corphish_Mini", Corphish_Mini, Vec2(0.f, 0.f), Vec2(97.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	m_pPokemonInventory->AddPokemon(Corphish);


	/*CPokemon* Illumise = new CPokemon;
	Illumise->SetName(L"ILLUMISE");
	CTexture* Illumise_Mini = CResMgr::GetInst()->FindTexture(L"Illumise_Mini");
	Illumise->Create_Pokemon(L"Illumise_Mini", nullptr, 143, 27, Vec2(0.f, 0.f), Vec2(383.f, 261.f));
	Illumise->GetAnimator()->CreateAnimation(L"Illumise_Mini", Illumise_Mini, Vec2(0.f, 0.f), Vec2(69.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	m_pPokemonInventory->AddPokemon(Illumise);*/


	CIllumise* Illumise = new CIllumise;
	Illumise->SetHPMax(300);
	Illumise->SetCurrentHP(300);
	Illumise->SetLevel(27);
	Illumise->SetEXPMax(100);
	Illumise->SetCurrentEXP(40);
	Instantiate(Illumise, Vec2(0.f, 0.f), LAYER::POKEMON);
	

	// 수정부분
	Illumise->SetOffset(Vec2(383.f, 261.f));
	Illumise->SetInventoryTexture(L"Illumise_Mini");
	CTexture* Illumise_Mini = CResMgr::GetInst()->FindTexture(L"Illumise_Mini");
	Illumise->GetAnimator()->CreateAnimation(L"Illumise_Mini", Illumise_Mini, Vec2(0.f, 0.f), Vec2(69.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	m_pPokemonInventory->AddPokemon(Illumise);




	/*CPokemon* Slaking = new CPokemon;
	Slaking->SetName(L"SLAKING");
	CTexture* Slaking_Mini = CResMgr::GetInst()->FindTexture(L"Slaking_Mini");
	Slaking->Create_Pokemon(L"Slaking_Mini", nullptr, 130, 42, Vec2(0.f, 0.f), Vec2(383.f, 357.f));
	Slaking->GetAnimator()->CreateAnimation(L"Slaking_Mini", Slaking_Mini, Vec2(0.f, 0.f), Vec2(81.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	m_pPokemonInventory->AddPokemon(Slaking);*/

	CSlaking* Slaking = new CSlaking;
	Slaking->SetHPMax(600);
	Slaking->SetCurrentHP(600);
	Slaking->SetLevel(42);
	Slaking->SetEXPMax(100);
	Slaking->SetCurrentEXP(40);
	Slaking->SetPokemonOffset(Vec2(0.f, 9.f));
	Instantiate(Slaking, Vec2(0.f, 0.f), LAYER::POKEMON);

	// 수정부분
	Slaking->SetOffset(Vec2(383.f, 357.f));
	Slaking->SetInventoryTexture(L"Slaking_Mini");
	CTexture* Slaking_Mini = CResMgr::GetInst()->FindTexture(L"Slaking_Mini");
	Slaking->GetAnimator()->CreateAnimation(L"Slaking_Mini", Slaking_Mini, Vec2(0.f, 0.f), Vec2(81.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	m_pPokemonInventory->AddPokemon(Slaking);




	//CPokemon* Minun = new CPokemon;
	//Minun->SetName(L"MINUN");
	//CTexture* Minun_Mini = CResMgr::GetInst()->FindTexture(L"Minun_Mini");
	//Minun->Create_Pokemon(L"Minun_Mini", nullptr, 30, 12, Vec2(0.f, 0.f), Vec2(383.f, 454.f));
	//Minun->GetAnimator()->CreateAnimation(L"Minun_Mini", Minun_Mini, Vec2(0.f, 0.f), Vec2(62.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	//m_pPokemonInventory->AddPokemon(Minun);

	CMinun* Minun = new CMinun;
	Minun->SetHPMax(30);
	Minun->SetCurrentHP(30);
	Minun->SetLevel(12);
	Minun->SetEXPMax(100);
	Minun->SetCurrentEXP(40);
	Minun->SetPokemonOffset(Vec2(0.f, 9.f));
	Instantiate(Minun, Vec2(0.f, 0.f), LAYER::POKEMON);


	// 수정부분
	Minun->SetOffset(Vec2(383.f, 454.f));
	Minun->SetInventoryTexture(L"Minun_Mini");
	CTexture* Minun_Mini = CResMgr::GetInst()->FindTexture(L"Minun_Mini");
	Minun->GetAnimator()->CreateAnimation(L"Minun_Mini", Minun_Mini, Vec2(0.f, 0.f), Vec2(62.f, 80.f), Vec2(0.f, 0.f), 2, 0.5f);
	m_pPokemonInventory->AddPokemon(Minun);
}



void CStartLevel::LoadMap(wstring _PathName)
{
	wstring strTileFolderPath = CPathMgr::GetInst()->GetContentPath();
	wstring tileFolder = L"tile\\";
	strTileFolderPath += tileFolder;
	strTileFolderPath += _PathName;

	FILE* pFile = nullptr;
	_wfopen_s(&pFile, strTileFolderPath.c_str(), L"rb");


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
		//AddCreatedMap(XCount, YCount, XStartPos, YStartPos, (MAP_NAME)Map);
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

		if (Npc->GetNPCType() == NPC_TYPE::CASHIER)
		{
			Npc->GetCollider()->SetScale(Vec2((UINT)TILE_SIZE * 2, (UINT)TILE_SIZE));
		}
	}

	fclose(pFile);
}

void CStartLevel::LoadSound()
{

}
