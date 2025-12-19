#include "pch.h"
#include "Stage_Hidden.h"

Stage_Hidden::Stage_Hidden()
{
}

Stage_Hidden::~Stage_Hidden()
{
}

void Stage_Hidden::Init()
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
		player->SetPos(340.f, WINCY - 100.f);
		player->SetPetPos({ 340.f, WINCY - 100.f });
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
		door->SetPos(260.f, WINCY - 140.f);
		door->SetSize(40.f, 120.f);
		door->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(DOOR, door);
	}
	else
	{
		_wave1 = true;
		_wave2 = true;

		GET_SINGLE(ObjectManager)->Clear(DOOR);
	}

	Object* potal2 = new Potal(SceneType::Stage_07, &_EndLocation, ChangeLocation::LEFT);
	potal2->Init();
	potal2->SetPos(220.f, WINCY - 140.f);
	potal2->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal2);
}

void Stage_Hidden::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Key_Input();
	UpdateUi();

	Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetPlayer());

	if (player->GetUnHit())
	{
		Object* potal2 = new Potal(SceneType::Stage_07, &_EndLocation, ChangeLocation::LEFT);
		potal2->Init();
		potal2->SetPos(player->GetPos().x,player->GetPos().y);
		potal2->SetSize(40.f, 120.f);
		GET_SINGLE(ObjectManager)->Add(POTAL, potal2);
	}

	if(!_isClear)
		_waveTime += deltaTime;

	if (_waveTime > 4.f)
	{
		if (!_sumon1)
		{
			Object* spawner = new MonsterSpawner(MT::Bee);
			spawner->SetPos(440.f, 260.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Bee);
			spawner->SetPos(WINCX - 440.f, WINCY - 140.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			_sumon1 = true;
		}
	}

	if (_waveTime > 8.f)
	{
		if (!_sumon2)
		{
			Object* spawner = new MonsterSpawner(MT::Octopus);
			spawner->SetPos(440.f, WINCY - 140.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Octopus);
			spawner->SetPos(WINCX - 440.f, WINCY - 140.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			_sumon2 = true;
		}
	}

	if (_waveTime > 12.f)
	{
		if (!_sumon3)
		{
			Object* spawner = new MonsterSpawner(MT::Bat);
			spawner->SetPos(440.f, 260.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Bat);
			spawner->SetPos(WINCX - 440.f, WINCY - 140.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Spore);
			spawner->SetPos(WINCX - 440.f, WINCY - 100.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			_sumon3 = true;
		}
	}

	if (_waveTime > 16.f)
	{
		if (!_sumon4)
		{
			Object* spawner = new MonsterSpawner(MT::Octopus);
			spawner->SetPos(440.f, 260.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Octopus);
			spawner->SetPos(WINCX - 440.f, WINCY - 140.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Bat);
			spawner->SetPos(WINCX /2, WINCY/2);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			_sumon4 = true;
		}
	}

	if (_waveTime > 20.f)
	{
		if (!_sumon5)
		{
			Object* spawner = new MonsterSpawner(MT::Bee);
			spawner->SetPos(440.f, WINCY - 140.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Bee);
			spawner->SetPos(WINCX - 440.f, WINCY - 140.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Octopus);
			spawner->SetPos(440.f, WINCY - 140.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Octopus);
			spawner->SetPos(WINCX - 440.f, WINCY - 140.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Spore);
			spawner->SetPos(WINCX - 440.f, WINCY - 100.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Spore);
			spawner->SetPos(440.f, WINCY - 100.f);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Bat);
			spawner->SetPos(520, WINCY - 360);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			spawner = new MonsterSpawner(MT::Bat);
			spawner->SetPos(WINCX - 520, WINCY - 360);
			spawner->Init();
			GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

			_sumon5 = true;
		}
	}


	if (_waveTime > 25.f && !_isClear)
	{
		_wave1 = true;
		_wave2 = true;
		_isClear = true;
		_waveTime = 0.f;

		GET_SINGLE(ObjectManager)->Clear(DOOR);
		GET_SINGLE(SoundManager)->PlayBGM(L"Win");

		GET_SINGLE(ObjectManager)->Clear(MONSTER);

		Object* item3 = new Item(L"Pury");
		static_cast<Item*>(item3)->SetItemType(ItemType::Pury);
		item3->SetPos(WINCX / 2, WINCY /2);
		item3->Init();
		GET_SINGLE(ObjectManager)->Add(ITEM, item3);
	}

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

		GET_SINGLE(ObjectManager)->Clear(DOOR);
		GET_SINGLE(SoundManager)->PlayBGM(L"TheEntangledIngress");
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

void Stage_Hidden::Late_Update()
{
}

void Stage_Hidden::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	GET_SINGLE(ObjectManager)->Render(_renderTarget);

	Super::Render(_renderTarget);
}

void Stage_Hidden::Release()
{
}

void Stage_Hidden::Wave1()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Object* spawner = new MonsterSpawner(MT::Bee);
	spawner->SetPos(400.f, 260.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bee);
	spawner->SetPos(WINCX - 400.f, 260.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);
	GET_SINGLE(SoundManager)->PlayBGM(L"Fast");

}

void Stage_Hidden::Wave2()
{
}

void Stage_Hidden::SetTile()
{
	TilemapObject* tileObject = new TilemapObject();
	_tilemapObject = tileObject;

	GET_SINGLE(ObjectManager)->Add(TILE, _tilemapObject);

	Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Hidden");
	tm->SetMapSize({ WINCX / 40.f, WINCY / 40.f });
	tm->SetTileSize(40);

	GET_SINGLE(ResourceManager)->LoadTilemap(L"Hidden", L"Tilemap\\Hidden.txt");

	_tilemapObject->SetTilemap(tm);
}

void Stage_Hidden::SetMiniMap()
{
	Object* mp = new Map_Normal(8);
	mp->Init();
	mp->SetPos(WINCX - 100.f, 100.f);
	GET_SINGLE(ObjectManager)->Add(UI, mp);
}
