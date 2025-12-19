#include "pch.h"
#include "Pury_item.h"

Pury_item::Pury_item()
{
}

Pury_item::~Pury_item()
{
	Safe_Delete(_flipbook);
}

void Pury_item::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 80.f,80.f };
	_info._flipX = false;
	_info._hp = 1;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.8f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 7;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPury_1", tex, 704, 1008, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPury_2", tex, 736, 1008, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPury_3", tex, 768, 1008, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPury_4", tex, 800, 1008, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPury_5", tex, 832, 1008, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPury_6", tex, 864, 1008, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPury_7", tex, 896, 1008, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemPury_8", tex, 928, 1008, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPury_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPury_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPury_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPury_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPury_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPury_6");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPury_7");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemPury_8");
	_flipbook->AddSprite(sp);

}

int Pury_item::Update()
{
	Super::Flipbook_Update();

	if (_info._hp <= 0)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Pury_item::Late_Update()
{
}

void Pury_item::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
