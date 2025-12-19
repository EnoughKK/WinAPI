#include "pch.h"
#include "PlayerHP_Ui.h"

PlayerHP_Ui::PlayerHP_Ui()
{
}

PlayerHP_Ui::~PlayerHP_Ui()
{
}

void PlayerHP_Ui::Init()
{
	_info._pos = { 100.f, 45.f };
	_info._size = { 123.f, 27.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;

	// DrawTExt

	DWriteCreateFactory(
		DWRITE_FACTORY_TYPE_SHARED,
		__uuidof(IDWriteFactory),
		reinterpret_cast<IUnknown**>(&_writeFactory)
	);

	_writeFactory->CreateTextFormat(
		L"Press Start 2P",                 // 폰트 이름
		nullptr,
		DWRITE_FONT_WEIGHT_BOLD,
		DWRITE_FONT_STYLE_NORMAL,
		DWRITE_FONT_STRETCH_NORMAL,
		18.0f,                       // 폰트 크기
		L"en-US",
		&_textFormat
	);

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerHP_Ui");
}

int PlayerHP_Ui::Update()
{
	return OBJ_NOEVENT;
}

void PlayerHP_Ui::Late_Update()
{
}

void PlayerHP_Ui::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	int maxHp = 20.f;
	int hp = 20.f;

	if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
	{
		Object* player = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front();
		maxHp = player->GetMaxHp();
		hp = player->GetHp();
	}

	// 브러쉬
	ID2D1SolidColorBrush* _brush = nullptr;

	_renderTarget->CreateSolidColorBrush(
		D2D1::ColorF(D2D1::ColorF::Orange),
		&_brush
	);

	float LT_x = _info._pos.x - _info._size.cx / 2 + 2.f;
	float LT_y = _info._pos.y - _info._size.cy / 2 + 2.f;
	float RD_x = _info._pos.x + _info._size.cx / 2 - 2.f;
	float RD_y = _info._pos.y + _info._size.cy / 2 - 2.f;

	float nowHp = _info._pos.x - _info._size.cx / 2 + 2.f + (_info._size.cx - 4.f) * (float)hp / (float)maxHp;

	// 출력 위치와 크기 지정
	D2D1_RECT_F layoutRect = D2D1::RectF(LT_x, LT_y,
		nowHp, RD_y);

	_renderTarget->FillRectangle(&layoutRect, _brush);

	Super::UiRender(_renderTarget);

	_renderTarget->CreateSolidColorBrush(
		D2D1::ColorF(D2D1::ColorF::White),
		&_brush
	);

	wstring text = std::format(L"{:02}/{:02}", hp, maxHp);

	LT_x = _info._pos.x - _info._size.cx / 2 + 20.f;
	LT_y = _info._pos.y - _info._size.cy / 2 - 7.f;
	RD_x = _info._pos.x + _info._size.cx / 2;
	RD_y = _info._pos.y + _info._size.cy / 2 - 7.f;

	layoutRect = D2D1::RectF(LT_x, LT_y,
		RD_x, RD_y);

	_renderTarget->DrawText(
		text.c_str(),
		static_cast<UINT32>(text.size()),
		_textFormat,
		&layoutRect,
		_brush
	);
}

void PlayerHP_Ui::Release()
{
}

void PlayerHP_Ui::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerHP_Ui", tex, 1778, 153, 51, 11);
}
