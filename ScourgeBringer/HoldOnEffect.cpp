#include "pch.h"
#include "HoldOnEffect.h"

HoldOnEffect::HoldOnEffect()
{
}

HoldOnEffect::~HoldOnEffect()
{
	Safe_Delete(_flipbook);
}

void HoldOnEffect::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 80.f,80.f };
	_info._flipX = false;
	_info._hp = 1;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.15f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 2;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

	GET_SINGLE(ResourceManager)->CreateSprite(L"HoldOnEffect_1", tex, 192, 1056, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HoldOnEffect_2", tex, 224, 1056, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HoldOnEffect_3", tex, 256, 1056, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HoldOnEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HoldOnEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HoldOnEffect_3");
	_flipbook->AddSprite(sp);
}

int HoldOnEffect::Update()
{
	Super::Flipbook_Update();

	if (_info._hp <= 0)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void HoldOnEffect::Late_Update()
{
}

void HoldOnEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
