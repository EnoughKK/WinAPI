#include "pch.h"
#include "Goro.h"
#include "TextBallon.h"

Goro::Goro()
{
}

Goro::~Goro()
{
}

void Goro::Init()
{
    _flipbook = new FlipBook;

    GET_SINGLE(ResourceManager)->AddFlipbook(L"Goro", _flipbook);
    _info._size = { 120.f, 120.f };
    _info._flipX = false;
    _info._angle = 0.f;

    Texture* tex = nullptr;
    Sprite* sp = nullptr;
    FLIPBOOK_INFO info = {};

    info.duration = 2.2f;
    info.size = { 120.f, 120.f };
    info.start = 0;
    info.end = 21;
    info.loop = true;

    _flipbook->SetInfo(info);

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Door_0");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_1", tex, 784,   160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_2", tex, 832,   160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_3", tex, 880,   160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_4", tex, 928,   160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_5", tex, 976,   160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_6", tex, 1024,  160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_7", tex, 1072,  160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_8", tex, 1120,  160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_9", tex, 1168,  160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_10", tex, 1216, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_11", tex, 1264, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_12", tex, 1312, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_13", tex, 1360, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_14", tex, 1408, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_15", tex, 1456, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_16", tex, 1504, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_17", tex, 1552, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_18", tex, 1600, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_19", tex, 1648, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_20", tex, 1696, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_21", tex, 1744, 160, 48, 48);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_22", tex, 1792, 160, 48, 48);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_1");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_2");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_3");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_4");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_5");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_6");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_7");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_8");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_9");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_10");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_11");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_12");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_13");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_14");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_15");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_16");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_17");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_18");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_19");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_20");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_21");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_22");
    _flipbook->AddSprite(sp);
}

int Goro::Update()
{
    Super::Flipbook_Update();

    Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

    _sumTime += deltaTime;

    if (_isOpen)
    {
        if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::LeftMouse))
        {
            if (_textBallon)
            {
                _textBallon->SetOpen(false);
                _textBallon = nullptr;
            }
            _isOpen = false;
        }
    }
    else if (GET_SINGLE(CollisionManager)->OnlyCheck(player, this))
    {
        if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::LeftMouse))
        {
            _textBallon = new TextBallon;
            _textBallon->Init();
            _textBallon->SetPos(WINCX / 2, 160.f);
            GET_SINGLE(ObjectManager)->Add(EFFECT, _textBallon);

            _isOpen = true;
        }
    }

    return OBJ_NOEVENT;
}

void Goro::Late_Update()
{
}

void Goro::Render(ID2D1HwndRenderTarget* _renderTarget)
{


    Super::Render(_renderTarget);
}
