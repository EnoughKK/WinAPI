#include "pch.h"
#include "Item_ShotGun.h"

Item_ShotGun::Item_ShotGun()
{
}

Item_ShotGun::~Item_ShotGun()
{
	Safe_Delete(_flipbook);
}

void Item_ShotGun::Init()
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
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemShotGun_1", tex, 384, 128, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemShotGun_2", tex, 416, 128, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemShotGun_3", tex, 448, 128, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemShotGun_4", tex, 480, 128, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ItemShotGun_5", tex, 512, 128, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemShotGun_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemShotGun_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemShotGun_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemShotGun_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemShotGun_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ItemShotGun_1");
	_flipbook->AddSprite(sp);
}

int Item_ShotGun::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_delay += deltaTime;

	if (_delay > 3.0)
	{
		_idx = 0;
		_delay = 0.f;
	}

	Super::Flipbook_Update();

	if (_info._hp <= 0)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Item_ShotGun::Late_Update()
{
}

void Item_ShotGun::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
