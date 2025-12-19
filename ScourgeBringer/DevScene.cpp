#include "pch.h"
#include "DevScene.h"
#include "Texture.h"
#include "Background.h"
#include "Background_02.h"
#include "Tree.h"
#include "LobbyFloor.h"
#include "DoorEffect.h"
#include "ChimneyEffect.h"
#include "Object.h"
#include "Player.h"

DevScene::DevScene()
{
}

DevScene::~DevScene()
{
}

void DevScene::Init()
{
	Load_Resource();
    CreateSprite();
    SetBackground();

    Object* player = new Player;
    player->Init();
    GET_SINGLE(ObjectManager)->Add(PLAYER, player);
}

void DevScene::Update()
{
    GET_SINGLE(ObjectManager)->Update();

}

void DevScene::Late_Update()
{
    GET_SINGLE(ObjectManager)->Late_Update();
}

void DevScene::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    GET_SINGLE(ObjectManager)->Render(_renderTarget);
}

void DevScene::Release()
{

}

void DevScene::Load_Resource()
{
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_0", L"Sprite\\Common\\common_0.png");
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_2", L"Sprite\\Common\\common_2.png");
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_11", L"Sprite\\Common\\common_11.png");
    GET_SINGLE(ResourceManager)->LoadTexture(L"Tileset_1", L"Sprite\\TileSet\\tileset_1.png");
}

void DevScene::CreateSprite()
{
    Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_11");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Background_01", tex, 480, 540, 480, 270); // 남색 배경

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_2");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Background_02", tex, 0, 0, 480, 270); 

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Tileset_1");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Tree", tex, 0, 0, 400, 224);


}

void DevScene::SetBackground()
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
