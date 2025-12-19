#include "pch.h"
#include "BlackOutEffect.h"

BlackOutEffect::BlackOutEffect()
{
}

BlackOutEffect::~BlackOutEffect()
{
}

void BlackOutEffect::Init()
{
}

int BlackOutEffect::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_sumTime += deltaTime;

	if (_sumTime > 0.2f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void BlackOutEffect::Late_Update()
{
}

void BlackOutEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	ID2D1SolidColorBrush* _brush = nullptr;

	_renderTarget->CreateSolidColorBrush(
		D2D1::ColorF(D2D1::ColorF::Black),
		&_brush
	);

	D2D1_RECT_F layoutRect = D2D1::RectF(0.f, 0.f, WINCX, WINCY);

	_renderTarget->FillRectangle(&layoutRect, _brush);

	if (_brush)
		_brush->Release();
}
