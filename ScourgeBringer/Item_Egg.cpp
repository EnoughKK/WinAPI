#include "pch.h"
#include "Item_Egg.h"

Item_Egg::Item_Egg()
{
}

Item_Egg::~Item_Egg()
{
	Safe_Delete(_flipbook);
}

void Item_Egg::Init()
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

	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemEgg_1", tex, 704, 336, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemEgg_2", tex, 736, 336, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemEgg_3", tex, 768, 336, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemEgg_4", tex, 800, 336, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemEgg_5", tex, 832, 336, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemEgg_6", tex, 864, 336, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemEgg_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemEgg_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemEgg_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemEgg_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemEgg_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemEgg_6");
	_flipbook->AddSprite(sp);

}

int Item_Egg::Update()
{
	Super::Flipbook_Update();

    if (_info._hp <= 0)
        return OBJ_DEAD;

    return OBJ_NOEVENT;
}

void Item_Egg::Late_Update()
{
}

void Item_Egg::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);
}
