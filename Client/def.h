#pragma once

#define DIRECTINPUT_VERSION 0x0800


#define SINGLE(type) public:\
					 static type* GetInst()\
					 {\
						 static type inst;\
						 return &inst;\
					 }\
					 private:\
						type();\
						~type();

#define DT CTimeMgr::GetInst()->GetDeltaTime()


#define IsTap(key) CKeyMgr::GetInst()->GetKeyState(key) == KEY_STATE::TAP
#define IsPressed(key) CKeyMgr::GetInst()->GetKeyState(key) == KEY_STATE::PRESSED
#define IsRelease(key) CKeyMgr::GetInst()->GetKeyState(key) == KEY_STATE::RELEASE
#define MOUSE_POS CKeyMgr::GetInst()->GetMousePos()

#define DEL(p) if(nullptr != p) delete p;
#define PI 3.1415926535f

#define CLONE(type) virtual type* Clone() { return new type(*this); }
#define CLONE_DEACTIVATE(type) virtual type* Clone() { assert(nullptr); return nullptr; }

#define TILE_SIZE 64

#define TILE_EDITOR_ROW 5
#define TILE_EDITOR_COLUMN 6





enum class LEVEL_TYPE
{
	START,
	STAGE_01,
	STAGE_02,
	STAGE_03,
	EDITOR,
	INTRO,

	END,
};

enum class PEN_TYPE
{
	RED,
	GREEN,
	BLUE,
	YELLOW,
	ORANGE,
	PURPLE,

	END,
};


enum class LAYER
{
	BACKGROUND,
	TILE,
	//PLATFORM,
	DEFAULT,
	ITEM,
	NPC,
	PLAYER,
	CHARACTER,
	FRONT_TILE,
	PROBE = 9,
	HUD = 10,
	TEXT = 11,		
	POKEMON = 12,
	UI = 13,
	MOUSE = 14,
	OUTLAYER = 15,
	END = 16	
};


enum class EVENT_TYPE
{
	CREATE_OBJECT,	//	wParam : Object Adress   lParam : Layer Type
	DELETE_OBJECT,	//  wParam : Object Adress
	LEVEL_CHANGE,	//  wParam : LEVEL_TYPE(Next Level Type)
	CHANGE_AI_STATE, // wParam : AI Component Adress, lParam : Next State Name
	CHANGE_GAME_STATE, // wParam : CurrentLevel  lParam : Next Game State
	CHANGE_GAME_STATE_DETAIL, // wParam Current Level lParam :Next Game State Detail
	//DELETE_COLLIDER, // wParam : Object Address
};

enum class CAMERA_EFFECT
{
	FADE_IN,
	FADE_OUT,
	XAXIS_FADE_IN,
	NONE,
};

enum class MAP_NAME
{
	// 꼭 새로운 맵은 아래로 추가해야됨 안그러면 번호 다 꼬임
	FIRST,
	SECOND,
	TAECHO,
	DOCTORHOUSE,
	NONE,
};

enum class TILE_TYPE
{
	COLLIDER,
	COLLIDER_DELETE,
	LINECOLLIDER,
	OBJECT,
	OBJECT_DELETE,
	WALL,
	GRASS,
	FRONT_TILE,
	HILL,
	HILL_UP,
	HILL_DOWN,
	HILL_LEFT,
	HILL_RIGHT,
	NPC,
	DOCTOR,
	MOM,
	NURSE,
	CASHIER,
	PORTAL_START,
	PORTAL_DEST,
	NONE,
};

enum class COLLIDER_TYPE
{
	WALL,
	GRASS,
	GRASS_FRONT,
	PORTAL,
	NPC,
	ITEM,
	FRONT_TILE,
	HILL,
	HILL_RIGHT,
	HILL_LEFT,
	HILL_UP,
	HILL_DOWN,
	DOCTOR,
	NURSE,
	MOM,
	CASHIER,
	PORTAL_START,
	PORTAL_DEST,
	NONE,
	COLLIDER,
};

enum class NPC_TYPE
{
	DOCTOR,
	MOM,
	NURSE,
	CASHIER,
	NONE,
};

enum class GAME_STATE
{
	GAME_PLAY,
	MENU,
	TEXT,
	STORE,
	STORE_BUY,
	STORE_BUY_QUANTITY,
	ITEM_BUY_FINAL_CHECK,
	STORE_ITEM_GIVING,
	POKEMON_INVENTORY,
	POKEMON_INVENTORY_CHOOSE_WHAT_TO_DO,
	CHAR_INVENTORY,
	BATTLE,
	NONE,
};

enum class GAME_STATE_DETAIL
{
	CHOOSE_POKEMON,
	NONE,
	POKEMON_CHANGE_FIRST,
	BATTLE_POKEMON_CHANGE_FIRST,
	STORE_SELECT_ITEM,
	BATTLE_ENCOUNTER,
	BATTLE_MAIN,
	PLAYER_ATTACK,
	MONSTER_ATTACK,
	ENEMY_DEAD,
};

enum class HUD_STATE
{
	MENU,
	POKEMON_INVENTORY,
	POKEMON_INVENTORY_CHOOSE_WHAT_TO_DO,
	CHARACTER_INVNETORY,
	NONE,
};

enum class BAG_TAB
{
	ITEMS,
	POKEBALLS,
	BERRIES,
	KEYITEMS,
	TMS_HMS,
	END,
};

