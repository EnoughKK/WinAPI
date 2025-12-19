#include "pch.h"
#include "RockEffect.h"

RockEffect::RockEffect()
{
}

RockEffect::~RockEffect()
{
}

void RockEffect::Init()
{
	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2, WINCY / 2 - 330.f };
	_info._size = { 700.f, 200.f };
	_info._flipX = false;
	_info._angle = 0.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 1.8f;
	info.size = { 700.f, 200.f };
	info.start = 0;
	info.end = 17;
	info.loop = true;

	_flipbook->SetInfo(info);

	GET_SINGLE(ResourceManager)->AddFlipbook(L"RockEffect", _flipbook);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_2");

	{
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_1", tex, 0,    1872, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_2", tex, 224,  1872, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_3", tex, 448,  1872, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_4", tex, 672,  1872, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_5", tex, 896,  1872, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_6", tex, 1120, 1872, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_7", tex, 1344, 1872, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_8", tex, 1568, 1872, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_9", tex, 1792, 1872, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_10", tex, 0, 1968, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_11", tex, 224, 1968, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_12", tex, 448, 1968, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_13", tex, 672, 1968, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_14", tex, 896, 1968, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_15", tex, 1120, 1968, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_16", tex, 1344, 1968, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_17", tex, 1568, 1968, 224, 64);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockEffect_18", tex, 1792, 1968, 224, 64);
	}

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_1");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_2");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_3");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_4");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_5");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_6");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_7");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_8");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_9");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_10");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_11");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_12");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_13");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_14");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_15");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_16");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_17");
	_flipbook->AddSprite(sp);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockEffect_18");
	_flipbook->AddSprite(sp);
}

int RockEffect::Update()
{
	Super::Flipbook_Update();

	return OBJ_NOEVENT;
}

void RockEffect::Late_Update()
{
}

void RockEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
