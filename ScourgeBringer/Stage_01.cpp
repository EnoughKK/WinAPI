#include "pch.h"
#include "Stage_01.h"
#include "Goro.h"

Stage_01::Stage_01()
{
}

Stage_01::~Stage_01()
{
}

void Stage_01::Init()
{
	Load_Resource();
	CreateSprite();
	SetBackground();
	SetTile();

	_isClear = true;

	if (GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
	{
		Object* player = new Player;
		player->Init();
		GET_SINGLE(ObjectManager)->Add(PLAYER, player);

	}

	Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetPlayer());
	
	Object* npc = new Goro;
	npc->SetPos(WINCX - 460.f, WINCY - 140.f);
	npc->Init();
	GET_SINGLE(ObjectManager)->Add(NPC, npc);

	switch (_StartLocation)
	{
	case CL::LEFT :
		player->SetPos(280.f, 420.f);
		player->SetPetPos({ 280.f, 420.f });
		break;
	case CL::RIGHT:
		player->SetPos(WINCX - 240.f, 420.f);
		player->SetDir({ -1.f, 0.f });
		player->SetFlip(true);
		player->SetPetPos({ WINCX - 240.f, 420.f });
		break;
	case CL::None:
		player->SetPos(620.f, 420.f);
		player->Sumon();
		break;
	}

	Object* potal = new Potal(SceneType::Stage_02, &_EndLocation, ChangeLocation::RIGHT);
	potal->Init();
	potal->SetPos(WINCX - 180.f, 380.f);
	potal->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal);

	potal = new Potal(SceneType::Stage_04, &_EndLocation, ChangeLocation::LEFT);
	potal->Init();
	potal->SetPos(220.f, 380.f);
	potal->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal);

	Object* potal2 = new Potal(SceneType::StageBoss, &_EndLocation, ChangeLocation::UP);
	potal2->Init();
	potal2->SetPos(660.f, 60.f);
	potal2->SetSize(120.f, 40.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal2);

	InitUi();
	SetMiniMap();
	

	Object* doorMark = new Door_Mark;
	doorMark->Init();
	doorMark->SetPos(WINCX - 220.f, 380.f);
	doorMark->SetSize(40.f, 40.f);
	doorMark->SetAngle(0.f);
	GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

	doorMark = new Door_Mark;
	doorMark->Init();
	doorMark->SetPos(260.f, 380.f);
	doorMark->SetSize(40.f, 40.f);
	doorMark->SetAngle(180.f);
	GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

	GET_SINGLE(SoundManager)->PlayBGM(L"Forest");
}

void Stage_01::Update()
{
	_isClear = true;

	Key_Input();
	UpdateUi();

	if (_isESC)
	{
		GET_SINGLE(ObjectManager)->Update(UI);
		GET_SINGLE(ObjectManager)->Update(BUTTON);
		GET_SINGLE(ObjectManager)->Update(MOUSEPOINT);
	}
	else
		GET_SINGLE(ObjectManager)->Update();
}

void Stage_01::Late_Update()
{
}

void Stage_01::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	GET_SINGLE(ObjectManager)->Render(_renderTarget);

	Super::Render(_renderTarget);
}

void Stage_01::Release()
{
}

void Stage_01::SetTile()
{
	TilemapObject* tileObject = new TilemapObject();
	_tilemapObject = tileObject;

	GET_SINGLE(ObjectManager)->Add(TILE, _tilemapObject);

	Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Stage_01");
	tm->SetMapSize({ WINCX / 40.f, WINCY / 40.f });
	tm->SetTileSize(40);

	GET_SINGLE(ResourceManager)->LoadTilemap(L"Stage_01", L"Tilemap\\Stage_01.txt");

	_tilemapObject->SetTilemap(tm);
}

void Stage_01::SetMiniMap()
{
	

	Object* mp = new Map_Normal(9);
	mp->Init();
	mp->SetPos(WINCX - 100.f, 100.f);
	GET_SINGLE(ObjectManager)->Add(UI, mp);

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_01))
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

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_04))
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

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_05))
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

}
