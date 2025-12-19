#include "pch.h"
#include "Item_Power.h"

Item_Power::Item_Power()
{
}

Item_Power::~Item_Power()
{
    Safe_Delete(_flipbook);
}

void Item_Power::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 80.f,80.f };
	_info._flipX = false;
	_info._hp = 1;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.6f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 5;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPower_1", tex, 704, 848, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPower_2", tex, 736, 848, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPower_3", tex, 768, 848, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPower_4", tex, 800, 848, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPower_5", tex, 832, 848, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPower_6", tex, 864, 848, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPower_7", tex, 896, 848, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPower_8", tex, 928, 848, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPower_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPower_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPower_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPower_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPower_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPower_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPower_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPower_8");
	_flipbook->AddSprite(sp);

}

int Item_Power::Update()
{
	Super::Flipbook_Update();

	if (_info._hp <= 0)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Item_Power::Late_Update()
{
}

void Item_Power::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
