#include "pch.h"
#include "Stage_02.h"
#include "Player.h"
#include "Background.h"
#include "TextButton.h"
#include "PlayerHP_Ui.h"
#include "PlayerHeart.h"
#include "BloodCoin.h"
#include "SkillCoin.h"
#include "BloodNumber.h"
#include "SkillNumber.h"
#include "Bullet_Ui.h"
#include "GunBackground.h"
#include "GunImage.h"
#include "MiniMap.h"
#include "StoreNPC.h"
#include "Item.h"
#include "Item_Egg.h"
#include "Power_Ui.h"
#include "Fly.h"
#include "Bat.h"
#include "Octopus.h"
#include "Spore.h"
#include "Guardian.h"


Stage_02::Stage_02()
{
}

Stage_02::~Stage_02()
{
}

void Stage_02::Init()
{
	Load_Resource();
	CreateSprite();
	SetBackground();
	SetTile();

	Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetPlayer());

	player->GetBulletCnt() = 6;

	switch (_StartLocation)
	{
	case CL::LEFT:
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
		break;
	}

	InitUi();
	SetMiniMap();

	Object* potal = new Potal(SceneType::Stage_01, &_EndLocation, ChangeLocation::LEFT);
	potal->Init();
	potal->SetPos(180.f, 380.f);
	potal->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal);

	potal = new Potal(SceneType::Stage_03, &_EndLocation, ChangeLocation::RIGHT);
	potal->Init();
	potal->SetPos(WINCX - 180.f, 380.f);
	potal->SetSize(40.f, 120.f);
	GET_SINGLE(ObjectManager)->Add(POTAL, potal);

	if (!_isClear)
	{
		Wave1();

		Object* door = new Door;
		door->Init();
		door->SetPos(220.f, 380.f);
		door->SetSize(40.f, 120.f);
		door->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(DOOR, door);

		door = new Door;
		door->Init();
		door->SetPos(WINCX - 220.f, 380.f);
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
		doorMark->SetPos(260.f, 380.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(WINCX - 220.f, 380.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(0.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);
	}

}

void Stage_02::Update()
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
		doorMark->SetPos(220.f, 380.f);
		doorMark->SetSize(40.f, 40.f);
		doorMark->SetAngle(180.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, doorMark);

		doorMark = new Door_Mark;
		doorMark->Init();
		doorMark->SetPos(WINCX - 220.f, 380.f);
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

void Stage_02::Late_Update()
{
	GET_SINGLE(ObjectManager)->Late_Update();
}

void Stage_02::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	GET_SINGLE(ObjectManager)->Render(_renderTarget);

	Super::Render(_renderTarget);
}

void Stage_02::Release()
{
}

void Stage_02::Load_Resource()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_0", L"Sprite\\Common\\common_0.png");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_3", L"Sprite\\Common\\common_3.png");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_10", L"Sprite\\Common\\common_10.png");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_11", L"Sprite\\Common\\common_11.png");
	GET_SINGLE(ResourceManager)->LoadTexture(L"TileSet_0", L"Sprite\\TileSet\\tileset_0.png");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Tileset_1", L"Sprite\\TileSet\\tileset_1.png");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Door_0", L"Sprite\\Door\\door_0.png");
}

void Stage_02::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_11");
	GET_SINGLE(ResourceManager)->CreateSprite(L"Background_01", tex, 480, 540, 480, 270); // 남색 배경

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"TileSet_0");
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_01", tex, 128, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_02", tex, 144, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_03", tex, 160, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_04", tex, 176, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_05", tex, 192, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_06", tex, 208, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_07", tex, 224, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_08", tex, 240, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_09", tex, 64, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_10", tex, 80, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_11", tex, 96, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_12", tex, 112, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_13", tex, 0, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_14", tex, 16, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_15", tex, 80, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_16", tex, 0, 112, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_17", tex, 16, 112, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_18", tex, 32, 112, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_19", tex, 48, 112, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_20", tex, 80, 112, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_21", tex, 0, 128, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_22", tex, 0, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_23", tex, 96, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_24", tex, 112, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_25", tex, 160, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_26", tex, 176, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_27", tex, 192, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_28", tex, 176, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_29", tex, 192, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_30", tex, 208, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_31", tex, 224, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_32", tex, 240, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_33", tex, 256, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_34", tex, 272, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_35", tex, 288, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_36", tex, 304, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_37", tex, 320, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_38", tex, 336, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_39", tex, 304, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_40", tex, 320, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_41", tex, 336, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_42", tex, 496, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_43", tex, 480, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_44", tex, 496, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_01", tex, 0, 176, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_02", tex, 16, 176, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_03", tex, 32, 176, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_04", tex, 48, 176, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_05", tex, 64, 176, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_06", tex, 80, 176, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_07", tex, 0, 224, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_08", tex, 16, 224, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_09", tex, 32, 224, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_10", tex, 48, 224, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_11", tex, 64, 224, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"uTile_12", tex, 80, 224, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_45", tex, 64, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_46", tex, 80, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_47", tex, 96, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_48", tex, 112, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_49", tex, 64, 32, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_50", tex, 80, 32, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_51", tex, 96, 32, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_52", tex, 112, 32, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_49", tex, 64, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_50", tex, 80, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_51", tex, 96, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_52", tex, 112, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_53", tex, 128, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_54", tex, 144, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_55", tex, 160, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_56", tex, 176, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_57", tex, 32, 32, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_58", tex, 48, 32, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_59", tex, 32, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_60", tex, 48, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_61", tex, 0, 64, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_62", tex, 16, 64, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_63", tex, 0, 80, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_64", tex, 16, 80, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_65", tex, 32, 64, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_66", tex, 48, 64, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_67", tex, 32, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_68", tex, 48, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_69", tex, 320, 32, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_70", tex, 336, 32, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_71", tex, 96, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_72", tex, 112, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_73", tex, 0, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_74", tex, 0, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_75", tex, 16, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_76", tex, 16, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_77", tex, 32, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_78", tex, 32, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_79", tex, 48, 0, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_80", tex, 48, 16, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_81", tex, 64, 64, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_82", tex, 64, 80, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_83", tex, 80, 64, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_84", tex, 80, 80, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_85", tex, 96, 64, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_86", tex, 96, 80, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_87", tex, 64, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_88", tex, 80, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_89", tex, 96, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_90", tex, 112, 48, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_91", tex, 112, 64, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_92", tex, 112, 80, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_93", tex, 16, 128, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_94", tex, 16, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_95", tex, 32, 128, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_96", tex, 32, 144, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_97", tex, 128, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_98", tex, 128, 112, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_99", tex, 144, 96, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Tile_100", tex, 144, 112, 16, 16);
}

void Stage_02::SetBackground()
{
	Object* background_01 = new Background;
	background_01->Init();
	GET_SINGLE(ObjectManager)->Add(BACKGROUND, background_01);
}

void Stage_02::SetTile()
{
	TilemapObject* tileObject = new TilemapObject();
	_tilemapObject = tileObject;

	GET_SINGLE(ObjectManager)->Add(TILE, _tilemapObject);

	Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Stage_02");
	tm->SetMapSize({ WINCX / 40.f, WINCY / 40.f });
	tm->SetTileSize(40);

	GET_SINGLE(ResourceManager)->LoadTilemap(L"Stage_02", L"Tilemap\\Stage_02.txt");

	_tilemapObject->SetTilemap(tm);
}

void Stage_02::InitUi()
{
	Object* playerHP_ui = new PlayerHP_Ui;
	playerHP_ui->Init();
	GET_SINGLE(ObjectManager)->Add(UI, playerHP_ui);

	Object* playerHeart = new PlayerHeart;
	playerHeart->Init();
	GET_SINGLE(ObjectManager)->Add(UI, playerHeart);

	Object* power_Ui = new Power_Ui;
	power_Ui->Init();
	GET_SINGLE(ObjectManager)->Add(UI, power_Ui);

	Object* bloodCoin = new BloodCoin;
	bloodCoin->Init();
	GET_SINGLE(ObjectManager)->Add(UI, bloodCoin);

	_bloodNumber1 = new BloodNumber;
	_bloodNumber1->Init();
	GET_SINGLE(ObjectManager)->Add(UI, _bloodNumber1);

	_bloodNumber2 = new BloodNumber;
	_bloodNumber2->Init();
	_bloodNumber2->SetPos(WINCX - 110.f, WINCY - 81.f);
	GET_SINGLE(ObjectManager)->Add(UI, _bloodNumber2);

	_bloodNumber3 = new BloodNumber;
	_bloodNumber3->Init();
	_bloodNumber3->SetPos(WINCX - 130.f, WINCY - 81.f);
	GET_SINGLE(ObjectManager)->Add(UI, _bloodNumber3);

	Object* skillNumber1 = new SkillNumber;
	skillNumber1->Init();
	GET_SINGLE(ObjectManager)->Add(UI, skillNumber1);

	Object* skillNumber2 = new SkillNumber;
	skillNumber2->Init();
	skillNumber2->SetPos(WINCX - 110.f, WINCY - 42.f);
	GET_SINGLE(ObjectManager)->Add(UI, skillNumber2);

	Object* skillNumber3 = new SkillNumber;
	skillNumber3->Init();
	skillNumber3->SetPos(WINCX - 130.f, WINCY - 42.f);
	GET_SINGLE(ObjectManager)->Add(UI, skillNumber3);

	Object* skillCoin = new SkillCoin;
	skillCoin->Init();
	GET_SINGLE(ObjectManager)->Add(UI, skillCoin);

	_bullet1_ui = new Bullet_Ui;
	_bullet1_ui->Init();
	GET_SINGLE(ObjectManager)->Add(UI, _bullet1_ui);

	_bullet2_ui = new Bullet_Ui;
	_bullet2_ui->Init();
	_bullet2_ui->SetPos(45.f, WINCY / 2 + 35.f);
	GET_SINGLE(ObjectManager)->Add(UI, _bullet2_ui);

	_bullet3_ui = new Bullet_Ui;
	_bullet3_ui->Init();
	_bullet3_ui->SetPos(45.f, WINCY / 2 + 80.f);
	GET_SINGLE(ObjectManager)->Add(UI, _bullet3_ui);

	_bullet4_ui = new Bullet_Ui;
	_bullet4_ui->Init();
	_bullet4_ui->SetPos(45.f, WINCY / 2 + 125.f);
	GET_SINGLE(ObjectManager)->Add(UI, _bullet4_ui);

	_bullet5_ui = new Bullet_Ui;
	_bullet5_ui->Init();
	_bullet5_ui->SetPos(45.f, WINCY / 2 + 170.f);
	GET_SINGLE(ObjectManager)->Add(UI, _bullet5_ui);

	_bullet6_ui = new Bullet_Ui;
	_bullet6_ui->Init();
	_bullet6_ui->SetPos(45.f, WINCY / 2 + 215.f);
	GET_SINGLE(ObjectManager)->Add(UI, _bullet6_ui);

	Object* gunBackground = new GunBackground;
	gunBackground->Init();
	GET_SINGLE(ObjectManager)->Add(UI, gunBackground);

	Object* gunImage = new GunImage;
	gunImage->Init();
	GET_SINGLE(ObjectManager)->Add(UI, gunImage);

	Object* minimap = new MiniMap;
	minimap->Init();
	GET_SINGLE(ObjectManager)->Add(UI, minimap);
}

void Stage_02::UpdateUi()
{
	if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
	{
		Object* player = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front();
		int blood = player->GetBlood();

		if (blood > 0)
		{
			_bloodNumber1->SetBlood(blood % 10);
			_bloodNumber2->SetBlood(10);
			_bloodNumber3->SetBlood(10);
			if (blood > 10)
			{
				_bloodNumber2->SetBlood((int)(blood / 10) % 10);
				_bloodNumber3->SetBlood(10);
			}
			if (blood > 100)
			{
				_bloodNumber3->SetBlood((int)(blood / 100) % 10);
			}
		}

		int bulletCnt = static_cast<Player*>(player)->GetBulletCnt();

		switch (bulletCnt)
		{
		case 0:
			static_cast<Bullet_Ui*>(_bullet1_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet2_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet3_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet4_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet5_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet6_ui)->SetUsed(true);
			break;
		case 1:
			static_cast<Bullet_Ui*>(_bullet1_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet2_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet3_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet4_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet5_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet6_ui)->SetUsed(false);
			break;
		case 2:
			static_cast<Bullet_Ui*>(_bullet1_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet2_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet3_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet4_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet5_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet6_ui)->SetUsed(false);
			break;
		case 3:
			static_cast<Bullet_Ui*>(_bullet1_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet2_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet3_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet4_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet5_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet6_ui)->SetUsed(false);
			break;
		case 4:
			static_cast<Bullet_Ui*>(_bullet1_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet2_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet3_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet4_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet5_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet6_ui)->SetUsed(false);
			break;
		case 5:
			static_cast<Bullet_Ui*>(_bullet1_ui)->SetUsed(true);
			static_cast<Bullet_Ui*>(_bullet2_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet3_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet4_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet5_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet6_ui)->SetUsed(false);
			break;
		case 6:
			static_cast<Bullet_Ui*>(_bullet1_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet2_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet3_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet4_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet5_ui)->SetUsed(false);
			static_cast<Bullet_Ui*>(_bullet6_ui)->SetUsed(false);
			break;
		}

	}
}

void Stage_02::Key_Input()
{
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::ESC))
	{
		if (_isESC == false)
		{
			_isESC = true;

			_menuBack = new Background;
			_menuBack->Init();
			_menuBack->SetBlend(0.7f);
			GET_SINGLE(ObjectManager)->Add(UI, _menuBack);

			_goStartMenuButton = new TextButton(L"나가기", SceneType::StartScene);
			_goStartMenuButton->Init();
			_goStartMenuButton->SetPos(WINCX / 2, WINCY / 2);
			_goStartMenuButton->SetSize(150, 100);
			GET_SINGLE(ObjectManager)->Add(BUTTON, _goStartMenuButton);
		}
		else
		{
			_isESC = false;
			GET_SINGLE(ObjectManager)->Remove(UI, _menuBack);
			GET_SINGLE(ObjectManager)->Remove(BUTTON, _goStartMenuButton);
		}


	}
}

void Stage_02::SetMiniMap()
{
	Object* mp = new Map_Normal(2);
	mp->Init();
	mp->SetPos(WINCX - 100.f, 100.f);
	GET_SINGLE(ObjectManager)->Add(UI, mp);

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_03))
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

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::StageStore))
	{
		mp = new Map_Normal(5);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 25.f, 100.f + 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(4);
		mp->Init();
		mp->SetPos(WINCX - 100.f + 25.f, 100.f + 25.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_01))
	{
		mp = new Map_Normal(9);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 25.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}
	else
	{
		mp = new Map_Normal(9);
		mp->Init();
		mp->SetPos(WINCX - 100.f - 25.f, 100.f);
		GET_SINGLE(ObjectManager)->Add(UI, mp);
	}

	if (GET_SINGLE(SceneManager)->IsMapCleared((int)SceneType::Stage_04))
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

void Stage_02::Wave1()
{
	Object* spawner = new MonsterSpawner(MT::Bee);
	spawner->SetPos(500.f, 220.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bat);
	spawner->SetPos(WINCX - 380.f, 180.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bat);
	spawner->SetPos(WINCX - 380.f, WINCY - 140.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bee);
	spawner->SetPos(500.f, WINCY - 140.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(720.f, WINCY/2);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Spore);
	spawner->SetPos(WINCX / 2, WINCY - 100.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);
}

void Stage_02::Wave2()
{
	Object* spawner = new MonsterSpawner(MT::Bee);
	spawner->SetPos(500.f, 220.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(500.f, WINCY - 220.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Bat);
	spawner->SetPos(WINCX - 380.f, 180.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);

	spawner = new MonsterSpawner(MT::Octopus);
	spawner->SetPos(WINCX - 380.f, WINCY - 140.f);
	spawner->Init();
	GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, spawner);
}
