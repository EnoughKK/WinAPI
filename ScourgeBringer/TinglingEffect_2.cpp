#include "pch.h"
#include "TinglingEffect_2.h"

TinglingEffect_2::TinglingEffect_2()
{
}

TinglingEffect_2::~TinglingEffect_2()
{
    Safe_Delete(_flipbook);
}

void TinglingEffect_2::Init()
{
	_flipbook = new FlipBook;

	//_info._size = { 420.f,280.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.3f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 2;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"TinglingEffect_2_1", tex, 128, 1104, 112, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"TinglingEffect_2_2", tex, 240, 1104, 80, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"TinglingEffect_2_3", tex, 496, 1104, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TinglingEffect_2_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TinglingEffect_2_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TinglingEffect_2_3");
	_flipbook->AddSprite(sp);
}

int TinglingEffect_2::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.3f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void TinglingEffect_2::Late_Update()
{
}

void TinglingEffect_2::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);
}
