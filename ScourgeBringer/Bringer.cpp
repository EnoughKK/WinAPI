#include "pch.h"
#include "Bringer.h"

Bringer::Bringer()
{
}

Bringer::~Bringer()
{
}

void Bringer::Init()
{
	_flipbook = new FlipBook;

	_info._pos = { 180.f, WINCY / 2.f - 20.f};
	_info._size = { 60.f, 60.f };
	_info._flipX = false;
	_info._angle = 0.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.8f;
	info.size = { 50.f, 50.f };
	info.start = 0;
	info.end = 7;
	info.loop = true;

	_flipbook->SetInfo(info);
	GET_SINGLE(ResourceManager)->AddFlipbook(L"Bringer", _flipbook);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_2");

	{
		GET_SINGLE(ResourceManager)->CreateSprite(L"Bringer_1", tex, 480, 144, 16, 16);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Bringer_2", tex, 496, 144, 16, 16);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Bringer_3", tex, 512, 144, 16, 16);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Bringer_4", tex, 528, 144, 16, 16);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Bringer_5", tex, 544, 144, 16, 16);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Bringer_6", tex, 560, 144, 16, 16);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Bringer_7", tex, 576, 144, 16, 16);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Bringer_8", tex, 592, 144, 16, 16);
	}

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bringer_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bringer_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bringer_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bringer_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bringer_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bringer_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bringer_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bringer_8");
	_flipbook->AddSprite(sp);
}

int Bringer::Update()
{
	Super::Flipbook_Update();

	return OBJ_NOEVENT;
}

void Bringer::Late_Update()
{
}

void Bringer::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
