#include "pch.h"
#include "Hit_Orange.h"

Hit_Orange::Hit_Orange()
{
}

Hit_Orange::~Hit_Orange()
{
}

void Hit_Orange::Init()
{
	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { WINCX, WINCY };
}

int Hit_Orange::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_sumTime += deltaTime;

	if (_sumTime > 0.2f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Hit_Orange::Late_Update()
{
}

void Hit_Orange::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	ID2D1SolidColorBrush* _brush = nullptr;

	_renderTarget->CreateSolidColorBrush(
		D2D1::ColorF(D2D1::ColorF::Orange, 0.5f),
		&_brush
	);

	D2D1_RECT_F layoutRect = D2D1::RectF(0.f, 0.f, WINCX, WINCY);

	_renderTarget->FillRectangle(&layoutRect, _brush);

	if (_brush)
		_brush->Release();
}
