#include "pch.h"
#include "Stage_05.h"

Stage_05::Stage_05()
{
}

Stage_05::~Stage_05()
{
}

void Stage_05::Init()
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
		player->SetPos(260.f, 220.f);
		player->SetPetPos({ 220.f, 220.f });
		break;
	case CL::RIGHT:
		player->SetPos(WINCX - 300.f, 220.f);
		player->SetPetPos({ WINCX - 300.f, 220.f });
		player->SetDir({ -1.f, 0.f });
		player->SetFlip(true);
		break;
	case CL::DOWN:
		player->SetPos(620.f, WINCY - 100.f);
		player->SetPetPos({ 620.f, WINCY - 100.f });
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

		Object* door = new Door;
		door->Init();
		door->SetPos(220.f, 220.f);
		door->SetSize(40.f, 120.f);
		door->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(DOOR, door);

		door = new Door;
		door->Init();
		door->SetPos(WINCX - 260.f, 220.f);
		door->SetSize(40.f, 120.f);
		door->SetAngle(0.f);
		GET_SINGLE(ObjectManager)->Add(DOOR, door);

		door = new Door;
		door->Init();
		door->SetPos(620.f, WINCY - 60.f);
		door->SetSize(40.f, 120.f);
		door->SetAngle(90.f);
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
		doorMark->SetPos(220.f, 220.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(WINCX - 260.f, 220.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(0.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(620.f, WINCY - 60.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(90.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		GET_SINGLE(ObjectManager)->Clear(DOOR);
	}

	Object* potal = new Potal(SceneType::Stage_06, &_EndLocation, ChangeLocation::LEFT);
	potal->Init();
	potal->SetPos(180.f, 220.f);
	potal->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal);

	Object* potal2 = new Potal(SceneType::Stage_04, &_EndLocation, ChangeLocation::RIGHT);
	potal2->Init();
	potal2->SetPos(WINCX - 220.f, 220.f);
	potal2->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal2);

	Object* potal3 = new Potal(SceneType::Stage_07, &_EndLocation, ChangeLocation::DOWN);
	potal3->Init();
	potal3->SetPos(620.f, WINCY - 20.f);
	potal3->SetSize(120.f, 40.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal3);
}

void Stage_05::Update()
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
		doorMark->SetPos(220.f, 220.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(WINCX - 260.f, 220.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(0.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(620.f, WINCY - 60.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(90.f);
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

void Stage_05::Late_Update()
{
}

void Stage_05::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	GET_SINGLE(ObjectManager)->Render(_renderTarget);

	Super::Render(_renderTarget);
}

void Stage_05::Release()
{
}

void Stage_05::Wave1()
{
	Object* spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(340.f, 220.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(WINCX - 420.f, 220.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(WINCX/2, WINCY/2);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bat);
	spawner->SetPos(340.f, 380.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bat);
	spawner->SetPos(WINCX - 420.f, 380.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Spore);
	spawner->SetPos(WINCX/2, WINCY - 100.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);
}

void Stage_05::Wave2()
{
	Object* spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(340.f, 380.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(WINCX - 420.f, 380.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(620.f, 220.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bee);
	spawner->SetPos(540.f, 320.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bee);
	spawner->SetPos(700.f, 220.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bat);
	spawner->SetPos(480.f, WINCY - 140.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bat);
	spawner->SetPos(WINCX - 520.f, WINCY - 140.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Spore);
	spawner->SetPos(620.f, WINCY - 100.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);
}

void Stage_05::SetTile()
{
	TilemapObject* tileObject = new TilemapObject();
	_tilemapObject = tileObject;

	GET_SINGLE(ObjectManager)->Add(TILE, _tilemapObject);

	Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Stage_05");
	tm->SetMapSize({ WINCX / 40.f, WINCY / 40.f });
	tm->SetTileSize(40);

	GET_SINGLE(ResourceManager)->LoadTilemap(L"Stage_05", L"Tilemap\\Stage_05.txt");

	_tilemapObject->SetTilemap(tm);
}

void Stage_05::SetMiniMap()
{
	Object* mp = new Map_Normal(2);
	mp->Init();
	mp->SetPos(WINCX - 100.f, 100.f);
	GET_SINGLE(ObjectManager)->Add(UI, mp);

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_04))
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

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_01))
	{
		mp = new Map_Normal(9);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 50.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(9);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 50.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_06))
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

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::StageBoss))
	{
		mp = new Map_Normal(6);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 25.f, 100.f - 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(6);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 25.f, 100.f - 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_07))
	{
		mp = new Map_Normal(2);
		mp->Init();
		mp->SetPos(WINCX - 100.f, 100.f + 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(1);
		mp->Init();
		mp->SetPos(WINCX - 100.f, 100.f + 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
}
