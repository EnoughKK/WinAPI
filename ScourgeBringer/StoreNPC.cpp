#include "pch.h"
#include "StoreNPC.h"

StoreNPC::StoreNPC()
{
}

StoreNPC::~StoreNPC()
{
}

void StoreNPC::Init()
{
    _flipbook = new FlipBook;

    GET_SINGLE(ResourceManager)->AddFlipbook(L"Store_NPC", _flipbook);

    _info._pos = { 820.f, WINCY - 160.f };
    _info._size = { 120.f, 90.f };
    _info._flipX = false;
    _info._angle = 0.f;

    Texture* tex = nullptr;
    Sprite* sp = nullptr;
    FLIPBOOK_INFO info = {};

    info.duration = 0.6f;
    info.size = { 120.f, 90.f };
    info.start = 0;
    info.end = 5;
    info.loop = true;

    _flipbook->SetInfo(info);

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Door_0");

    {
        GET_SINGLE(ResourceManager)->CreateSprite(L"StoreNPC_1", tex, 1232, 1037, 48, 38);
        GET_SINGLE(ResourceManager)->CreateSprite(L"StoreNPC_2", tex, 1280, 1037, 48, 38);
        GET_SINGLE(ResourceManager)->CreateSprite(L"StoreNPC_3", tex, 1328, 1037, 48, 38);
        GET_SINGLE(ResourceManager)->CreateSprite(L"StoreNPC_4", tex, 1376, 1037, 48, 38);
        GET_SINGLE(ResourceManager)->CreateSprite(L"StoreNPC_5", tex, 1424, 1037, 48, 38);
        GET_SINGLE(ResourceManager)->CreateSprite(L"StoreNPC_6", tex, 1472, 1037, 48, 38);
    }

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"StoreNPC_1");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"StoreNPC_2");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"StoreNPC_3");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"StoreNPC_4");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"StoreNPC_5");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"StoreNPC_6");
    _flipbook->AddSprite(sp);
}

int StoreNPC::Update()
{
    Super::Flipbook_Update();

    Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

    if (GET_SINGLE(CollisionManager)->OnlyCheck(player, this))
    {

    }

    return OBJ_NOEVENT;
}

void StoreNPC::Late_Update()
{
}

void StoreNPC::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);
}
