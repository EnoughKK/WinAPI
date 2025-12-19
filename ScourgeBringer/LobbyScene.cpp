#include "pch.h"
#include "LobbyScene.h"
#include "Texture.h"
#include "Background.h"
#include "Background_02.h"
#include "Tree.h"
#include "LobbyFloor.h"
#include "DoorEffect.h"
#include "ChimneyEffect.h"
#include "Object.h"
#include "Player.h"
#include "Floor.h"
#include "Potal.h"
#include "Chimmney.h"


LobbyScene::LobbyScene()
{
}

LobbyScene::~LobbyScene()
{
}

void LobbyScene::Init()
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
    case CL::None:
        player->SetPos(500.f, WINCY - 140.f);
        player->Sumon();
        break;
    }

    // InitUi();
    Object* floor = new Floor;
    floor->Init();
    GET_SINGLE(ObjectManager)->Add(LineCol, floor);

    Object* potal = new Potal(SceneType::Stage_01, &_EndLocation, ChangeLocation::None);
    potal->Init();
    potal->SetPos(WINCX / 2, WINCY / 2);
    potal->SetSize(40.f, 40.f);
    static_cast<Potal*>(potal)->SetEffect(true);
    GET_SINGLE(ObjectManager)->Add(POTAL, potal);

    GET_SINGLE(SoundManager)->PlayBGM(L"Town");

    Object* chimmney = new Chimmney;
    chimmney->Init();
    GET_SINGLE(ObjectManager)->Add(EFFECT, chimmney);
}

void LobbyScene::Update()
{
    Key_Input();
    // UpdateUi();

    if (_isESC)
    {
        GET_SINGLE(ObjectManager)->Update(UI);
        GET_SINGLE(ObjectManager)->Update(BUTTON);
        GET_SINGLE(ObjectManager)->Update(MOUSEPOINT);
    }
    else
        GET_SINGLE(ObjectManager)->Update();

}

void LobbyScene::Late_Update()
{
    GET_SINGLE(ObjectManager)->Late_Update();
}

void LobbyScene::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    GET_SINGLE(ObjectManager)->Render(_renderTarget);

    Super::Render(_renderTarget);
}

void LobbyScene::Release()
{

}

void LobbyScene::Load_Resource()
{
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_0", L"Sprite\\Common\\common_0.png");
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_2", L"Sprite\\Common\\common_2.png");
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_3", L"Sprite\\Common\\common_3.png");
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_11", L"Sprite\\Common\\common_11.png");
    GET_SINGLE(ResourceManager)->LoadTexture(L"Tileset_1", L"Sprite\\TileSet\\tileset_1.png");
}

void LobbyScene::CreateSprite()
{
    Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_11");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Background_01", tex, 480, 540, 480, 270); // 남색 배경

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_2");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Background_02", tex, 0, 0, 480, 270);

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Tileset_1");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Tree", tex, 0, 0, 400, 224);


}

void LobbyScene::SetBackground()
{

    Object* background_01 = new Background;
    background_01->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, background_01);

    Object* background_02 = new Background_02;
    background_02->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, background_02);

    Object* chimney_effect = new ChimneyEffect;
    chimney_effect->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, chimney_effect);

    Object* tree = new Tree;
    tree->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, tree);

    Object* lobby_floor = new LobbyFloor;
    lobby_floor->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, lobby_floor);

    Object* door_effect = new DoorEffect;
    door_effect->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, door_effect);


}

void LobbyScene::SetTile()
{
    TilemapObject* tileObject = new TilemapObject();
    _tilemapObject = tileObject;

    GET_SINGLE(ObjectManager)->Add(TILE, _tilemapObject);

    Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Lobby_Scene");
    tm->SetMapSize({ WINCX / 40.f, WINCY / 40.f });
    tm->SetTileSize(40);

    GET_SINGLE(ResourceManager)->LoadTilemap(L"Lobby_Scene", L"Tilemap\\Lobby.txt");

    _tilemapObject->SetTilemap(tm);
}

void LobbyScene::GoDungeon()
{
}
