#include "pch.h"
#include "Stage_04.h"

Stage_04::Stage_04()
{
}

Stage_04::~Stage_04()
{
}

void Stage_04::Init()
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
	case CL::LEFT:
		player->SetPos(300.f, WINCY - 220.f);
		player->SetPetPos({ 300.f, WINCY - 220.f });
		break;
	case CL::RIGHT:
		player->SetPos(WINCX - 260.f, WINCY - 220.f);
		player->SetPetPos({ WINCX - 260.f, WINCY - 220.f });
		player->SetDir({ -1.f, 0.f });
		player->SetFlip(true);
		break;
	case CL::None:
		player->SetPos(WINCX - 260.f, WINCY - 220.f);
		break;
	}

	InitUi();
	SetMiniMap();

	if (!_isClear)
	{
		Wave1();

		Object* door = new Door;
		door->Init();
		door->SetPos(260.f, WINCY - 260.f);
		door->SetSize(40.f, 120.f);
		door->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(DOOR, door);

		door = new Door;
		door->Init();
		door->SetPos(WINCX - 220.f, WINCY - 260.f);
		door->SetSize(40.f, 120.f);
		door->SetAngle(0.f);
		GET_SINGLE(ObjectManager)->Add(DOOR, door);

		GET_SINGLE(SoundManager)->PlayBGM(L"Fury");
	}
	else
	{
		Wave1();

		_wave1 = true;
		_wave2 = true;

		Object* doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(260.f, WINCY - 260.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(WINCX - 220.f, WINCY - 260.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(0.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		GET_SINGLE(ObjectManager)->Clear(DOOR);
	}

	Object* potal = new Potal(SceneType::Stage_05, &_EndLocation, ChangeLocation::LEFT);
	potal->Init();
	potal->SetPos(220.f, WINCY - 260.f);
	potal->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal);

	Object* potal2 = new Potal(SceneType::Stage_01, &_EndLocation, ChangeLocation::RIGHT);
	potal2->Init();
	potal2->SetPos(WINCX - 180.f, WINCY - 260.f);
	potal2->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal2);
}

void Stage_04::Update()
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
		doorMark->SetPos(260.f, WINCY - 260.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(WINCX - 220.f, WINCY - 260.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(0.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		GET_SINGLE(ObjectManager)->Clear(DOOR);
		GET_SINGLE(SoundManager)->PlayBGM(L"Forest");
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

void Stage_04::Late_Update()
{
}

void Stage_04::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	GET_SINGLE(ObjectManager)->Render(_renderTarget);

	Super::Render(_renderTarget);
}

void Stage_04::Release()
{
}

void Stage_04::Wave1()
{
	Object* spawner = new MonsterSpawner(MT::Bat);
	spawner->SetPos(380.f, 440.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bat);
	spawner->SetPos(WINCX - 380.f, 440.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(500.f, 400.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(WINCX - 540.f, 400.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);
}

void Stage_04::Wave2()
{
	Object* spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(380.f, 440.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(WINCX - 380.f, 440.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bee);
	spawner->SetPos(500.f, 400.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bee);
	spawner->SetPos(WINCX - 540.f, 400.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);
}

void Stage_04::SetTile()
{
	TilemapObject* tileObject = new TilemapObject();
	_tilemapObject = tileObject;

	GET_SINGLE(ObjectManager)->Add(TILE, _tilemapObject);

	Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Stage_04");
	tm->SetMapSize({ WINCX / 40.f, WINCY / 40.f });
	tm->SetTileSize(40);

	GET_SINGLE(ResourceManager)->LoadTilemap(L"Stage_04", L"Tilemap\\Stage_04.txt");

	_tilemapObject->SetTilemap(tm);
}

void Stage_04::SetMiniMap()
{
	Object* mp = new Map_Normal(2);
	mp->Init();
	mp->SetPos(WINCX - 100.f, 100.f);
	GET_SINGLE(ObjectManager)->Add(UI, mp);

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_01))
	{
		mp = new Map_Normal(9);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 25.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(9);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 25.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_02))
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

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_05))
	{
		mp = new Map_Normal(2);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 25.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(1);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 25.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_06))
	{
		mp = new Map_Normal(2);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 50.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(1);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 50.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::StageBoss))
	{
		mp = new Map_Normal(6);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 50.f, 100.f - 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(6);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 50.f, 100.f - 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_07))
	{
		mp = new Map_Normal(2);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 25.f, 100.f + 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(1);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 25.f, 100.f + 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
}
