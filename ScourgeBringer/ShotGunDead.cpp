#include "pch.h"
#include "ShotGunDead.h"

ShotGunDead::ShotGunDead()
{
}

ShotGunDead::~ShotGunDead()
{
	Safe_Delete(_flipbook);
}

void ShotGunDead::Init()
{
	_flipbook = new FlipBook;
	_info._size = { 20.f, 20.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.3f;
	info.size = { _info._size.cy * 2, _info._size.cx * 2 };
	info.start = 0;
	info.end = 5;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Dead1", tex, 1536, 736, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Dead2", tex, 1568, 736, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Dead3", tex, 1600, 736, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Dead4", tex, 1632, 736, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Dead5", tex, 1664, 736, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Dead6", tex, 1696, 736, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Dead1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Dead2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Dead3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Dead4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Dead5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Dead6");
	_flipbook->AddSprite(sp);
}

int ShotGunDead::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.3f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void ShotGunDead::Late_Update()
{
}

void ShotGunDead::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
