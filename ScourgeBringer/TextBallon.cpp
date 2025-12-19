#include "pch.h"
#include "TextBallon.h"
#include "GoroSprite.h"

TextBallon::TextBallon()
{
}

TextBallon::~TextBallon()
{
}

void TextBallon::Init()
{
    CreateFlipbook();

    _flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"TextBallon_open");;

    DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&_writeFactory)
    );

    _writeFactory->CreateTextFormat(
        L"Pretendard SemiBold",                 // 폰트 이름
        nullptr,
        DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,
        20.0f,                       // 폰트 크기
        L"en-US",
        &_textFormat
    );

    TextInit();


}

int TextBallon::Update()
{
    if (_isOpen)
    {
        if (_changeFb)
        {
            _idx = 0;
            _changeFb = false;
        }
        GET_SINGLE(ResourceManager)->GetFlipbook(L"TextBallon_open");
    }

    if (!_isOpen)
    {
        if (_goroSprite != nullptr)
        {
            _goroSprite->SetHp(0);
        }

        if (!_changeFb)
        {
            _idx = 0;
            _changeFb = true;
        }
        _flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"TextBallon_close");
    }

    Super::Flipbook_Update();

    if (!_isOpen && _idx == 3)
        return OBJ_DEAD;

    return OBJ_NOEVENT;
}

void TextBallon::Late_Update()
{
}

void TextBallon::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);

    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

    _sumTime += deltaTime;

    if (_sumTime > 0.3f && _isOpen)
    {
        ID2D1SolidColorBrush* _textBrush = nullptr;
        ID2D1SolidColorBrush* _textBrush2 = nullptr;

        _renderTarget->CreateSolidColorBrush(
            D2D1::ColorF(D2D1::ColorF::Orange),
            &_textBrush
        );

        _renderTarget->CreateSolidColorBrush(
            D2D1::ColorF(D2D1::ColorF::Black),
            &_textBrush2
        );

        D2D1_RECT_F layoutRect = D2D1::RectF(_info._pos.x - 200.f, _info._pos.y - 20.f,
            _info._pos.x + 300.f, _info._pos.y + 20.f);

        _renderTarget->DrawText(
            _text.c_str(),
            static_cast<UINT32>(_text.size()),
            _textFormat,
            &layoutRect,
            _textBrush
        );

        D2D1_RECT_F layoutRect2 = D2D1::RectF(_info._pos.x - 320.f, _info._pos.y - 85.f,
            _info._pos.x - 30.f, _info._pos.y - 65.f);

        wstring _text2 = L"고로";

        _renderTarget->DrawText(
            _text2.c_str(),
            static_cast<UINT32>(_text2.size()),
            _textFormat,
            &layoutRect2,
            _textBrush
        );



        if (_Goro)
        {
            _goroSprite = new GoroSprite;
            _goroSprite->SetPos(_info._pos.x - 300, _info._pos.y);
            _goroSprite->Init();
            GET_SINGLE(ObjectManager)->Add(UI, _goroSprite);

            _Goro = false;
        }

        if (_textBrush)
            _textBrush->Release();
    }


}

void TextBallon::CreateFlipbook()
{
    FlipBook* _open = new FlipBook;

    GET_SINGLE(ResourceManager)->AddFlipbook(L"TextBallon_open", _open);
    _info._size = { 840.f, 160.f };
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

    _open->SetInfo(info);

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_1", tex, 0, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_2", tex, 336, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_3", tex, 672, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_4", tex, 1008, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_5", tex, 1344, 1920, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_6", tex, 1680, 1920, 336, 64);


    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_1");
    _open->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_2");
    _open->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_3");
    _open->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_4");
    _open->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_5");
    _open->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_6");
    _open->AddSprite(sp);

    FlipBook* _close = new FlipBook;

    GET_SINGLE(ResourceManager)->AddFlipbook(L"TextBallon_close", _close);
    _info._size = { 840.f, 160.f };
    _info._flipX = false;
    _info._angle = 0.f;

    tex = nullptr;
    sp = nullptr;
    info = {};

    info.duration = 0.2f;
    info.size = { _info._size.cx, _info._size.cy };
    info.start = 0;
    info.end = 3;
    info.loop = false;

    _close->SetInfo(info);

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_7", tex, 0, 1984, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_8", tex, 336, 1984, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_9", tex, 672, 1984, 336, 64);
    GET_SINGLE(ResourceManager)->CreateSprite(L"Ballon_10", tex, 1008, 1984, 336, 64);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_7");
    _close->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_8");
    _close->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_9");
    _close->AddSprite(sp);
    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Ballon_10");
    _close->AddSprite(sp);
}

void TextBallon::TextInit()
{
    switch (rand() % 2)
    {
    case 0:
        _text = L"ZzzZZz...Zzz...";
        break;
    case 1:
        _text = L"바위 거인을 잡아야되...";
        break;
    }
}
