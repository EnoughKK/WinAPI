#include "pch.h"
#include "RankingBoard.h"

RankingBoard::RankingBoard()
{
}

RankingBoard::~RankingBoard()
{

}

void RankingBoard::Init()
{
    _flipbook = new FlipBook;

    GET_SINGLE(ResourceManager)->AddFlipbook(L"TextBallon_open", _flipbook);
    _info._size = { 580.f, 500.f };
    _info._flipX = false;
    _info._angle = 0.f;

    Texture* tex = nullptr;
    Sprite* sp = nullptr;
    FLIPBOOK_INFO info = {};

    info.duration = 0.3f;
    info.size = { _info._size.cx, _info._size.cy };
    info.start = 0;
    info.end = 5;
    info.loop = false;

    _flipbook->SetInfo(info);

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_1", tex, 0, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_2", tex, 336, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_3", tex, 672, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_4", tex, 1008, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_5", tex, 1344, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_6", tex, 1680, 1920, 336, 64);


    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_1");
    _flipbook->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_2");
    _flipbook->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_3");
    _flipbook->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_4");
    _flipbook->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_5");
    _flipbook->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_6");
    _flipbook->AddSprite(sp);
}

int RankingBoard::Update()
{
    Super::Flipbook_Update();

    return OBJ_NOEVENT;
}

void RankingBoard::Late_Update()
{
}

void RankingBoard::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);
}
