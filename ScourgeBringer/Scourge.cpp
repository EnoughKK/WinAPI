#include "pch.h"
#include "Scourge.h"

Scourge::Scourge()
{
}

Scourge::~Scourge()
{
}

void Scourge::Init()
{
	_flipbook = new FlipBook;

	_info._pos = { 220.f, WINCY / 2.f };
	_info._size = { 160.f, 160.f };
	_info._flipX = false;
	_info._angle = 0.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.8f;
	info.size = { 160.f, 160.f };
	info.start = 0;
	info.end = 7;
	info.loop = true;

	_flipbook->SetInfo(info);

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Scourge", _flipbook);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_2");

	{
		GET_SINGLE(ResourceManager)->CreateSprite(L"Scourge_1", tex, 480, 160, 48, 48);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Scourge_2", tex, 528, 160, 48, 48);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Scourge_3", tex, 576, 160, 48, 48);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Scourge_4", tex, 624, 160, 48, 48);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Scourge_5", tex, 672, 160, 48, 48);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Scourge_6", tex, 720, 160, 48, 48);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Scourge_7", tex, 768, 160, 48, 48);
		GET_SINGLE(ResourceManager)->CreateSprite(L"Scourge_8", tex, 816, 160, 48, 48);

	}

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Scourge_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Scourge_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Scourge_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Scourge_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Scourge_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Scourge_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Scourge_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Scourge_8");
	_flipbook->AddSprite(sp);


}

int Scourge::Update()
{
	Super::Flipbook_Update();

	return OBJ_NOEVENT;
}

void Scourge::Late_Update()
{
}

void Scourge::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
