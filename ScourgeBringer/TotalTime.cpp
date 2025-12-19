#include "pch.h"
#include "TotalTime.h"

TotalTime::TotalTime()
{
}

TotalTime::~TotalTime()
{
}

void TotalTime::Init()
{
	_info._size = { 150.f, 50.f };
	_info._pos = { WINCX / 2, 60.f };

	DWriteCreateFactory(
		DWRITE_FACTORY_TYPE_SHARED,
		__uuidof(IDWriteFactory),
		reinterpret_cast<IUnknown**>(&_writeFactory)
	);

	_writeFactory->CreateTextFormat(
		L"Segoe UI",                 // 폰트 이름
		nullptr,
		DWRITE_FONT_WEIGHT_NORMAL,
		DWRITE_FONT_STYLE_NORMAL,
		DWRITE_FONT_STRETCH_NORMAL,
		36.0f,                       // 폰트 크기
		L"en-US",
		&_textFormat
	);
}

int TotalTime::Update()
{


	return OBJ_NOEVENT;
}

void TotalTime::Late_Update()
{
}

void TotalTime::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    float totalTime = GET_SINGLE(TimeManager)->GetTotalTime();

    int minutes = static_cast<int>(totalTime) / 60;
    int seconds = static_cast<int>(totalTime) % 60;
    int milliseconds = static_cast<int>((totalTime - static_cast<int>(totalTime)) * 100);

    wchar_t buffer[32];
    swprintf_s(buffer, L"%02d:%02d:%02d", minutes, seconds, milliseconds);
    wstring _text = buffer;

    D2D1_RECT_F layoutRect = D2D1::RectF(
        _info._pos.x - _info._size.cx / 2,
        _info._pos.y - _info._size.cy / 2,
        _info._pos.x + _info._size.cx / 2,
        _info._pos.y + _info._size.cy / 2
    );

    ID2D1SolidColorBrush* textBrush = nullptr;
    _renderTarget->CreateSolidColorBrush(
        D2D1::ColorF(D2D1::ColorF::Red),
        &textBrush
    );

    _renderTarget->DrawText(
        _text.c_str(),
        static_cast<UINT32>(_text.size()),
        _textFormat,
        &layoutRect,
        textBrush,
        D2D1_DRAW_TEXT_OPTIONS_NONE,
        DWRITE_MEASURING_MODE_NATURAL
    );

    if (textBrush) textBrush->Release();
}

void TotalTime::Release()
{
}
