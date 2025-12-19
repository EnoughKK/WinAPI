#include "pch.h"
#include "RockRazer.h"

RockRazer::RockRazer()
{
}

RockRazer::~RockRazer()
{
}

void RockRazer::Init()
{
	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2, WINCY / 2 + 85.f };
	_info._size = { 150.f, 450.f };
	_info._flipX = false;
	_info._angle = 0.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.8f;
	info.size = { 150.f, 450.f };
	info.start = 0;
	info.end = 15;
	info.loop = true;

	_flipbook->SetInfo(info);

	GET_SINGLE(ResourceManager)->AddFlipbook(L"RockRazer", _flipbook);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_2");

	{
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_1",  tex, 480, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_2",  tex, 544, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_3",  tex, 608, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_4",  tex, 672, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_5",  tex, 736, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_6",  tex, 800, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_7",  tex, 864, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_8",  tex, 928, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_9",  tex, 992, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_10", tex, 1056, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_11", tex, 1120, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_12", tex, 1184, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_13", tex, 1248, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_14", tex, 1312, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_15", tex, 1376, 448, 64, 192);
		GET_SINGLE(ResourceManager)->CreateSprite(L"RockRazer_16", tex, 1440, 448, 64, 192);
	}

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_9");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_10");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_11");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_12");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_13");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_14");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_15");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RockRazer_16");
	_flipbook->AddSprite(sp);
}

int RockRazer::Update()
{
	Super::Flipbook_Update();

	return OBJ_NOEVENT;
}

void RockRazer::Late_Update()
{
}

void RockRazer::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
