#include "pch.h"
#include "Stage_06.h"
#include "Boss_Door.h"
#include "Door_Side.h"
#include "Door_Up.h"
#include "Boss_Door.h"

Stage_06::Stage_06()
{
}

Stage_06::~Stage_06()
{
}

void Stage_06::Init()
{
	Load_Resource();
	CreateSprite();
	SetBackground();
	SetTile();

	if (GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
	{
		Object* player = new Player;
		player->Init();
		GET_SINGLE(ObjectManager)->Add(PLAYER, player);
	}

	Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetPlayer());

	switch (_StartLocation)
	{
	case CL::RIGHT:
		player->SetPos(WINCX - 260.f, 380.f);
		player->SetPetPos({ WINCX - 260.f, 380.f });
		break;
	case CL::UP:
		player->SetPos(660.f, 220.f);
		player->SetPetPos({ 660.f, 220.f });
		break;
	case CL::None:
		player->SetPos(220.f, 220.f);
		break;
	}

	InitUi();
	SetMiniMap();

	if (!_isClear)
	{
		Wave1();
	}
	else
	{
		_wave1 = true;
		_wave2 = true;

		Object* doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(WINCX - 220.f, 380.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(0.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(660.f, 220.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(-90.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		GET_SINGLE(ObjectManager)->Clear(DOOR);
	}

	Object* potal = new Potal(SceneType::Stage_05, &_EndLocation, ChangeLocation::RIGHT);
	potal->Init();
	potal->SetPos(WINCX - 180.f, 380.f);
	potal->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal);

	Object* potal2 = new Potal(SceneType::StageBoss, &_EndLocation, ChangeLocation::UP);
	potal2->Init();
	potal2->SetPos(660.f, 140.f);
	potal2->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal2);

	DoorInit();
}

void Stage_06::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Key_Input();
	UpdateUi();

	if (!_wave1 && GET_SINGLE(ObjectManager)->GetObjectList(MONSTER)->empty() &&
		GET_SINGLE(ObjectManager)->GetObjectList(SETMONSTER)->empty())
	{
		_sumTime += deltaTime;

		_wave1 = true;
		Wave2();
	}

	if (_wave1 && !_wave2 && GET_SINGLE(ObjectManager)->GetObjectList(MONSTER)->empty()
		&& GET_SINGLE(ObjectManager)->GetObjectList(SETMONSTER)->empty())
	{
		_wave2 = true;
		_isClear = true;

		Object* doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(WINCX - 220.f, 380.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(0.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(660.f, 220.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(-90.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		//GET_SINGLE(ObjectManager)->Clear(DOOR);
	}

	if (_isESC)
	{
		GET_SINGLE(ObjectManager)->Update(UI);
		GET_SINGLE(ObjectManager)->Update(BUTTON);
		GET_SINGLE(ObjectManager)->Update(MOUSEPOINT);
	}
	else
		GET_SINGLE(ObjectManager)->Update();
}

void Stage_06::Late_Update()
{
}

void Stage_06::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	GET_SINGLE(ObjectManager)->Render(_renderTarget);

	Super::Render(_renderTarget);
}

void Stage_06::Release()
{
}

void Stage_06::Wave1()
{
}

void Stage_06::Wave2()
{
}

void Stage_06::SetTile()
{
	TilemapObject* tileObject = new TilemapObject();
	_tilemapObject = tileObject;

	GET_SINGLE(ObjectManager)->Add(TILE, _tilemapObject);

	Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Stage_06");
	tm->SetMapSize({ WINCX / 40.f, WINCY / 40.f });
	tm->SetTileSize(40);

	GET_SINGLE(ResourceManager)->LoadTilemap(L"Stage_06", L"Tilemap\\Stage_06.txt");

	_tilemapObject->SetTilemap(tm);
}

void Stage_06::DoorInit()
{
	Object* door = new Door_Up;
	door->SetPos(660.f, 140.f);
	door->SetAngle(0.f);
	door->Init();
	GET_SINGLE(ObjectManager)->Add(DOOR, door);

	door = new Boss_Door;
	door->SetPos(660.f, 240.f);
	door->SetAngle(0.f);
	door->Init();
	GET_SINGLE(ObjectManager)->Add(DOOR, door);

	door = new Door_Side;
	door->SetPos(540.f, 200.f);
	door->SetAngle(0.f);
	door->Init();
	GET_SINGLE(ObjectManager)->Add(DOOR, door);

	door = new Door_Side;
	door->SetPos(780.f, 200.f);
	door->SetAngle(0.f);
	door->SetFlip(true);
	door->Init();
	GET_SINGLE(ObjectManager)->Add(DOOR, door);
}

void Stage_06::SetMiniMap()
{
	Object* mp = new Map_Normal(2);
	mp->Init();
	mp->SetPos(WINCX - 100.f, 100.f);
	GET_SINGLE(ObjectManager)->Add(UI, mp);

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_05))
	{
		mp = new Map_Normal(2);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 25.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(1);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 25.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_07))
	{
		mp = new Map_Normal(2);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 25.f, 100.f + 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(1);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 25.f, 100.f + 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_04))
	{
		mp = new Map_Normal(2);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 50.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(1);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 50.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::StageBoss))
	{
		mp = new Map_Normal(6);
		mp->Init();
		mp->SetPos(WINCX - 100.f, 100.f - 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(6);
		mp->Init();
		mp->SetPos(WINCX - 100.f, 100.f - 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
}
