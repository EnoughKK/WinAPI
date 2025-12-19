#include "pch.h"
#include "EditorScene.h"
#include "Background.h"
#include "Player.h"
#include "Tree.h"
#include "TextButton.h"

EditorScene::EditorScene()
{
}

EditorScene::~EditorScene()
{
}

void EditorScene::Init()
{
	Load_Resource();
	CreateSprite();
	SetBackground();

	TilemapObject* tileObject = new TilemapObject();
	tileObject->Init();
	tileObject->SetLive(false);
	_tilemapObject = tileObject;
	GET_SINGLE(ObjectManager)->Add(TILE, _tilemapObject);

	Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Test");
	tm->SetMapSize({ WINCX / 40.f, WINCY / 40.f });
	tm->SetTileSize(40);
	
	_tilemapObject->SetTilemap(tm);

}

void EditorScene::Update()
{
	Key_Input();

	if (_isESC)
	{
		GET_SINGLE(ObjectManager)->Update(UI);
		GET_SINGLE(ObjectManager)->Update(BUTTON);
	}
	else
		GET_SINGLE(ObjectManager)->Update();
}

void EditorScene::Late_Update()
{
	GET_SINGLE(ObjectManager)->Late_Update();

}

void EditorScene::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	_renderTarget->Clear(D2D1::ColorF(D2D1::ColorF::White));

	GET_SINGLE(ObjectManager)->Render(_renderTarget);

	

}

void EditorScene::Release()
{
}

void EditorScene::Load_Resource()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_11", L"Sprite\\Common\\common_11.png");
	GET_SINGLE(ResourceManager)->LoadTexture(L"TileSet_0", L"Sprite\\TileSet\\tileset_0.png");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Tileset_1", L"Sprite\\TileSet\\tileset_1.png");


}

void EditorScene::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_11");
	GET_SINGLE(ResourceManager)->CreateSprite(L"Background_01", tex, 480, 540, 480, 270); // 남색 배경

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Tileset_1");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Tree", tex, 0, 0, 400, 224);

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

void EditorScene::SetBackground()
{
	Object* background_01 = new Background;
	background_01->Init();
	GET_SINGLE(ObjectManager)->Add(BACKGROUND, background_01);

	//Object* tree = new Tree;
	//tree->Init();
	//GET_SINGLE(ObjectManager)->Add(BACKGROUND, tree);
}

void EditorScene::Key_Input()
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

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::O))
	{
		 GET_SINGLE(ResourceManager)->SaveTilemap(L"Test", L"Tilemap\\Stage_Boss.txt");
	}

	else if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::L))
	{
		GET_SINGLE(ResourceManager)->LoadTilemap(L"Test", L"Tilemap\\Stage_Boss.txt");
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::P))
	{
		if (GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
		{
			Object* player = new Player;
			player->Init();
			player->SetPos(WINCX / 2, WINCY / 2);
			GET_SINGLE(ObjectManager)->Add(PLAYER, player);
		}
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::C))
	{
		_pickTile = _pickTile ? false : true;

		if (_pickTile)
		{
			if (_pickTileObject == nullptr)
			{
				TilemapObject* tileObject = new TilemapObject();
				tileObject->Init();
				tileObject->SetLive(false);
				_pickTileObject = tileObject;

				GET_SINGLE(ObjectManager)->Add(TILE, _pickTileObject);

				Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"PickTile");
				tm->SetPickTileSize({ WINCX / 40.f - 4, WINCY / 40.f - 4 });
				tm->SetTileSize(40);
				_pickTileObject->SetType(1);
				_pickTileObject->SetTilemap(tm);
			}
			_pickTileObject->SetOpen(true);
			_tilemapObject->SetOpen(true);
		}
		else
		{
			_pickTileObject->SetOpen(false);
			_tilemapObject->SetOpen(false);
		}

	}
}
