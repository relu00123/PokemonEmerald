#pragma once
#include "CLevel.h"

class CHUD;
class CCharacter;
class CInventory;
class CPokemon;

class CStartLevel :
    public CLevel
{
private:
    GAME_STATE m_eCurrentGameState;
    GAME_STATE_DETAIL m_eCurrentDetailGameState;
    map<const wchar_t, const wchar_t*> m_InventoryFont;
    map<const wchar_t, const wchar_t*> m_TextFont;
    map<const wchar_t, const wchar_t*> m_BattleFont;
    map<const wchar_t, const wchar_t*> m_TextFontWhite;
    map<const wchar_t, const wchar_t*> m_Font;
    CHUD* m_pPokemonInventory;
    CCharacter* m_pMainCharacter;
    CInventory* m_pCharInventory;
    wstring m_wMonsterSkillName;

private:
    CPokemon* m_pMyPokemonBattle;
    CPokemon* m_pEnemyPokemonBattle;
    CPokemon* m_pEnemyPokemonSet[4];



// 배틀과 관련된 변수들 - Encounter
private:
    bool  m_bBattle_EncounterFinished;
    bool  m_bBattle_CameraMoved;
    bool  m_bCameraEffect1Used;
    bool  m_bIsEnemyPanelPrinted;
    bool  m_bAppearedPrinted;
    bool  m_bPokemonThrowed;
    bool  m_bIsThrowAble;
    float m_fBattleTime;
    bool  m_bPokemonSummonReady;
    bool  m_bBattle_Main_HUD_Created;
    bool  m_bFaintedPrinted;
    bool  m_bIsExpEarnAble;
    bool  m_bIsBattleEnded;
    bool  m_bEarnedExpPrinted;
    bool  m_bMonsterFallDown;
    bool  m_bMonsterAttackPrinted;
    bool  m_bMonsterAttacked;
    bool  m_bVision;


    bool m_bIsMeAttakAble;
    Vec2  m_vResetCamera;


    bool m_bIsFromBattle;



    bool m_bPlayerAttackPrinted;


// 배틀과 관련된 변수들 - 


public:
    GAME_STATE GetCurrentGameState() { return m_eCurrentGameState; }
    void SetCurrentGameState(GAME_STATE _GameState) { m_eCurrentGameState = _GameState; }

    GAME_STATE_DETAIL GetCurrentDetailGameState() { return m_eCurrentDetailGameState; }
    void SetCurrentDetailGameState(GAME_STATE_DETAIL _GameStateDetail) { m_eCurrentDetailGameState = _GameStateDetail; }

    CInventory* GetCharInventory() { return m_pCharInventory; }

public:
    virtual void init() override;
    virtual void tick() override;
    virtual void Enter() override;
    virtual void Exit() override;

public:
    void BattleTick();
    void BattleItoA(HDC _dc, Vec2 _StartPos, int _ChangeNumber, int _OffsetX, int _OffsetY);

public:
    void MakeThrowAble() { m_bIsThrowAble = true; }
    void MakeExpEarnAble();
    void MakeBattleEnded();
    void MakeMonsterFallDown() { m_bMonsterFallDown = true; }
    void MakeMeAttackAble();
    void MakeMonsterAttackPrinted() { m_bMonsterAttackPrinted = true; }
    void MakePlayerAttackPrinted() { m_bPlayerAttackPrinted = true; }
    void RunAwayCleanUp();
    void EnemyPokemonSetInit();

   
public:
    void LoadFont();
    void LoadInventoryFont();
    void LoadInventoryTex();
    void LoadStoreTex();
    void LoadItemTex();
    void LoadPokemonTex();
    void LoadBattleTex();
    void LoadPokemonInventoryTex();
    void init_PokemonInventory();
    void Cheat();
    
    map<const wchar_t, const wchar_t*>  GetInventoryFont() { return m_InventoryFont; }
    map<const wchar_t, const wchar_t*>  GetTextFont() { return m_TextFont; }
    map<const wchar_t, const wchar_t*>  GetBattleFont() { return m_BattleFont; }
    map<const wchar_t, const wchar_t*>  GetTextFontWhite() { return m_TextFontWhite; }
    map<const wchar_t, const wchar_t*>  GetFont() { return m_Font; }
    

public:
    CCharacter* GetMainCharacter() { return m_pMainCharacter; }
    void SetIsEnemyPanelPrinted(bool _State) { m_bIsEnemyPanelPrinted = _State; }
    bool GetIsEnemyPanelPrinted() { return m_bIsEnemyPanelPrinted; }
    void SetPokemonSummonReady(bool _State) { m_bPokemonSummonReady = _State; }
    void SetBattleEncounteredFinished(bool _State) { m_bBattle_EncounterFinished = _State; }
    void ToBattle_Main();

    CPokemon* GetMyPokemonBattle() { return m_pMyPokemonBattle; }
    CPokemon* GetEnemyPokemonBattle() { return m_pEnemyPokemonBattle;  }
    void SetMyPokmeonBattle(CPokemon* _pokemon) { m_pMyPokemonBattle = _pokemon; }

    bool GetIsFromBattle() { return m_bIsFromBattle; }
    void SetIsFromBattle(bool _State) { m_bIsFromBattle = _State; }

    bool GetVision() { return m_bVision; }

    void SetFont(map<const wchar_t, const wchar_t*> _Font) { m_Font = _Font; }
    void AttackTextPrint(int _Index);

    bool IsMonsterAttackPrinted() { return m_bMonsterAttackPrinted; }

    bool IsPlayerAttackPrinted() { return m_bPlayerAttackPrinted; }
    void SetPlayerAttackPrinted(bool _state) { m_bPlayerAttackPrinted = _state; }
    

public:
    void LoadMap(wstring _PathName);
    void LoadSound();

public:
    CStartLevel();
    ~CStartLevel();

};

