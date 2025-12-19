#pragma once

enum class SceneType
{
	None,
	DevScene,
	EditorScene,
	StartScene,
	TutorialScene,
	LobbyScene,
	StageStore,
	StageBoss,
	Stage_01,
	Stage_02,
	Stage_03,
	Stage_04,
	Stage_05,
	Stage_06,
	Stage_07,
	Hidden,

	End
};
typedef enum class ChangeLocation
{
	None,
	UP,
	DOWN,
	LEFT,
	RIGHT
}CL;

enum OBJID
{
	BACKGROUND,
	POTAL,
	TILE,
	ITEM,
	ITEMON,
	ITEMEFFECT,
	DOOR,

	LineCol,
	SETMONSTER,
	MONSTER,
	BOSS,
	BOSSBODY,
	HIT_EFFECT,
	NPC,

	PLAYER,
	PET,
	PLAYER_ATTACK,
	PLAYER_SMASH,

	PLAYER_PROJECTILE,
	MONSTER_PROJECTILE,
	
	EFFECT,
	SPECIAL_EFFECT,
	Time,
	UI,

	BUTTON,
	MOUSEPOINT,

	OBJ_END
};

enum class Hands
{
	Stand,
	Up,
	Side,
	Attack,
	Ready,
	Hit
};

enum class Heads
{
	Stand,
	Left,
	Right,
	Groggy
};

enum class Body
{
	Stand,
	Left,
	Right
};

enum class ItemState
{
	Normal,
	HoldOn,
};

enum class ItemType
{
	Egg,
	Power,
	ShotGun,
	Pury
};

enum class GunType
{
	Rifle,
	ShotGun
};

typedef enum class MonsterType
{
	Bat,
	Octopus,
	Spore,
	Bee,
}MT;

enum CHANNELID { SOUND_BGM, SOUND_EFFECT, MAXCHANNEL };

enum class SoundType
{
	BGM,
	Effect,
};