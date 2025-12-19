#include "pch.h"
#include "LobbyFloor.h"

LobbyFloor::LobbyFloor()
{
}

LobbyFloor::~LobbyFloor()
{
}

void LobbyFloor::Init()
{
    _flipbook = new FlipBook;

    GET_SINGLE(ResourceManager)->AddFlipbook(L"Lobby_Floor", _flipbook);

	_info._pos = { WINCX / 2.f, WINCY - 70.f };
	_info._size = { WINCX - 320.f, 32.f };
	_info._flipX = false;
	_info._angle = 0.f;

    Texture* tex = nullptr;
    Sprite* sp = nullptr;
    FLIPBOOK_INFO info = {};

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Tileset_1");

    // ¹Ù´Ú Å¸ÀÏ
    {
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor01", tex, 0, 240, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor02", tex, 0, 272, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor03", tex, 0, 304, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor04", tex, 0, 336, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor05", tex, 0, 368, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor06", tex, 0, 400, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor07", tex, 0, 432, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor08", tex, 0, 464, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor09", tex, 0, 496, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor10", tex, 0, 528, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor11", tex, 0, 560, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor12", tex, 0, 592, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor13", tex, 0, 624, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor14", tex, 0, 656, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor15", tex, 0, 688, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor16", tex, 0, 720, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor17", tex, 0, 752, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor18", tex, 0, 784, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor19", tex, 0, 816, 736, 16);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Lobby_floor20", tex, 0, 848, 736, 16);
    }

    info.duration = 2.0f;
    info.size = { WINCX - 320.f, 32 };
    info.start = 0;
    info.end = 19;
    info.loop = true;

    _flipbook->SetInfo(info);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor01");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor02");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor03");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor04");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor05");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor06");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor07");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor08");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor09");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor10");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor11");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor12");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor13");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor14");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor15");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor16");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor17");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor18");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor19");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Lobby_floor20");
    _flipbook->AddSprite(sp);
}

int LobbyFloor::Update()
{
	Super::Flipbook_Update();

	return OBJ_NOEVENT;
}

void LobbyFloor::Late_Update()
{
}

void LobbyFloor::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);
}
