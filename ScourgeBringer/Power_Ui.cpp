#include "pch.h"
#include "Power_Ui.h"
#include "Player.h"

Power_Ui::Power_Ui()
{
}

Power_Ui::~Power_Ui()
{
}

void Power_Ui::Init()
{
	_info._pos = { 40.f, 80.f };
	_info._size = { 30.f, 30.f };
	_info._flipX = false;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Power_Ui");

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
        18.0f,                       // 폰트 크기
        L"en-US",
        &_textFormat
    );
}

int Power_Ui::Update()
{

	return OBJ_NOEVENT;
}

void Power_Ui::Late_Update()
{
}

void Power_Ui::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Object* player = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front();
    int powerUp = static_cast<Player*>(player)->GetPowerUp();

    ID2D1SolidColorBrush* _textBrush = nullptr;

    _renderTarget->CreateSolidColorBrush(
        D2D1::ColorF(D2D1::ColorF::Orange),
        &_textBrush
    );

    // 출력 위치와 크기 지정
    D2D1_RECT_F layoutRect = D2D1::RectF(_info._pos.x + 15.f, _info._pos.y - 13.f,
        _info._pos.x + 80.f, _info._pos.y + 13.f);

    wstring text = std::format(L"+{}%", powerUp);

    _renderTarget->DrawText(
        text.c_str(),
        static_cast<UINT32>(text.size()),
        _textFormat,
        &layoutRect,
        _textBrush
    );

	Super::UiRender(_renderTarget);
}

void Power_Ui::Release()
{
}

void Power_Ui::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Power_Ui", tex, 1906, 736, 11, 11);
}
