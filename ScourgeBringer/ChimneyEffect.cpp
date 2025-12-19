#include "pch.h"
#include "ChimneyEffect.h"

ChimneyEffect::ChimneyEffect()
{
}

ChimneyEffect::~ChimneyEffect()
{
}

void ChimneyEffect::Init()
{
    _flipbook = new FlipBook;

    GET_SINGLE(ResourceManager)->AddFlipbook(L"Chimney_Effect", _flipbook);

    _info._pos = { 439.f, WINCY - 198.f };
    _info._size = { 110.f, 72.f };
    _info._flipX = false;
    _info._angle = 0.f;

    Texture* tex = nullptr;
    Sprite* sp = nullptr;
    FLIPBOOK_INFO info = {};

    info.duration = 1.7f;
    info.size = { 64.f, 32.f };
    info.start = 0;
    info.end = 16;
    info.loop = true;

    _flipbook->SetInfo(info);

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Tileset_1");

    // ±¼¶Ò ÀÌÆåÆ®
    {
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_1", tex, 0, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_2", tex, 48, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_3", tex, 96, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_4", tex, 144, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_5", tex, 192, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_6", tex, 240, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_7", tex, 288, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_8", tex, 336, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_9", tex, 384, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_10", tex, 432, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_11", tex, 480, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_12", tex, 528, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_13", tex, 576, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_14", tex, 624, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_15", tex, 672, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_16", tex, 720, 1856, 48, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"ChimneyEffect_17", tex, 768, 1856, 48, 32);
    }

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_1");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_2");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_3");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_4");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_5");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_6");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_7");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_8");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_9");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_10");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_11");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_12");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_13");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_14");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_15");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_16");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"ChimneyEffect_17");
    _flipbook->AddSprite(sp);
}

int ChimneyEffect::Update()
{
    Super::Flipbook_Update();

    return OBJ_NOEVENT;
}

void ChimneyEffect::Late_Update()
{
}

void ChimneyEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);
}
