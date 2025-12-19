#include "pch.h"
#include "ItemDelete.h"

ItemDelete::ItemDelete()
{
}

ItemDelete::~ItemDelete()
{
	Safe_Delete(_flipbook);
}

void ItemDelete::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 135.f, 135.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.45f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 8;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemDelete_1", tex, 1008, 208, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemDelete_2", tex, 1072, 208, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemDelete_3", tex, 1136, 208, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemDelete_4", tex, 1200, 208, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemDelete_5", tex, 1264, 208, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemDelete_6", tex, 1328, 208, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemDelete_7", tex, 1392, 208, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemDelete_8", tex, 1456, 208, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemDelete_9", tex, 1520, 208, 64, 64);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemDelete_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemDelete_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemDelete_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemDelete_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemDelete_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemDelete_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemDelete_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemDelete_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemDelete_9");
	_flipbook->AddSprite(sp);

}

int ItemDelete::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.45f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void ItemDelete::Late_Update()
{
}

void ItemDelete::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
