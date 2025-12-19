#include "pch.h"
#include "TextButton.h"

TextButton::TextButton()
{
}

TextButton::TextButton(const wstring text) : _text(text)
{
}

TextButton::TextButton(const wstring text, SceneType sceneType) : _text(text), _sceneType(sceneType)
{
}

TextButton::~TextButton()
{
}

void TextButton::Init()
{
	_info._pos = { 200.f, 500.f };
	_info._size = { 200.f,60.f };
	_info._flipX = false;
	_info._angle = 0.f;

	// DrawTExt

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

int TextButton::Update()
{
	POINT mousePos = GET_SINGLE(InputManager)->GetMousePos();

	float l = _info._pos.x - _info._size.cx / 2;
	float r = _info._pos.x + _info._size.cx / 2;
	float t = _info._pos.y - _info._size.cy / 2;
	float d = _info._pos.y + _info._size.cy / 2;

	if (mousePos.x > l && mousePos.x < r && mousePos.y > t && mousePos.y < d)
	{
		_color = D2D1::ColorF::White;

		if(GET_SINGLE(InputManager)->GetButtonDown(KeyType::LeftMouse))
		{
			GET_SINGLE(SceneManager)->ChangeScene(_sceneType);
			return CHANGE_SCENE;
		}
	}
	else
	{
		_color = D2D1::ColorF::Yellow;
		_isOnButton = false;
	}
		

    return OBJ_NOEVENT;
}

void TextButton::Late_Update()
{
}

void TextButton::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	// 브러쉬
	ID2D1SolidColorBrush* _textBrush = nullptr;

	_renderTarget->CreateSolidColorBrush(
		D2D1::ColorF(_color),
		&_textBrush
	);
	
	// 출력 위치와 크기 지정
	D2D1_RECT_F layoutRect = D2D1::RectF(_info._pos.x - _info._size.cx/2, _info._pos.y - _info._size.cy / 2,
										_info._pos.x + _info._size.cx / 2, _info._pos.y + _info._size.cy / 2);
	

	_renderTarget->DrawText(
		_text.c_str(),
		static_cast<UINT32>(_text.size()),
		_textFormat,
		&layoutRect,
		_textBrush
	);	

	if (_textBrush)
		_textBrush->Release();
}

void TextButton::Release()
{
}
