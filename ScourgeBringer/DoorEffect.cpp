#include "pch.h"
#include "DoorEffect.h"

DoorEffect::DoorEffect()
{
}

DoorEffect::~DoorEffect()
{
}

void DoorEffect::Init()
{
	_flipbook = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Door_Effect", _flipbook);

	_info._pos = { WINCX / 2.f, WINCY / 2.f + 20};
	_info._size = { 200.f, 200.f };
	_info._flipX = false;
	_info._angle = 0.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 1.1f;
	info.size = { 200.f, 200.f };
	info.start = 0;
	info.end = 11;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Tileset_1");

	// 나무문 플립북
	{
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_1", tex, 0, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_2", tex, 80, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_3", tex, 160, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_4", tex, 240, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_5", tex, 320, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_6", tex, 400, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_7", tex, 480, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_8", tex, 560, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_9", tex, 640, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_10", tex, 720, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_11", tex, 800, 1904, 80, 80);
		GET_SINGLE(ResourceManager)->CreateSprite(L"TreeDoorRed_12", tex, 880, 1904, 80, 80);
	}

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_9");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_10");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_11");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TreeDoorRed_12");
	_flipbook->AddSprite(sp);


}

int DoorEffect::Update()
{
	Super::Flipbook_Update();

	return OBJ_NOEVENT;
}

void DoorEffect::Late_Update()
{
}

void DoorEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
