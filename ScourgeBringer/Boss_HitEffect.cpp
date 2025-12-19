#include "pch.h"
#include "Boss_HitEffect.h"

Boss_HitEffect::Boss_HitEffect()
{
}

Boss_HitEffect::~Boss_HitEffect()
{
    Safe_Delete(_flipbook);
}

void Boss_HitEffect::Init()
{
	_sumTime = 0.f;

	switch (rand() % 2)
	{
	case 0:
		Effect1();
		break;
	case 1:
		Effect2();
		break;
	default:
		Effect1();
		break;
	}
	

}

int Boss_HitEffect::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.2f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Boss_HitEffect::Late_Update()
{
}

void Boss_HitEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Boss_HitEffect::Effect1()
{
	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2.f, WINCY / 2.f + 20 };
	_info._size = { 180.f, 120.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.2f;
	info.size = { 180.f, 120.f };
	info.start = 0;
	info.end = 3;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HitEffect1_1", tex, 240, 816, 48, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HitEffect1_2", tex, 288, 816, 48, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HitEffect1_3", tex, 336, 816, 48, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HitEffect1_4", tex, 384, 816, 48, 32);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HitEffect1_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HitEffect1_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HitEffect1_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HitEffect1_4");
	_flipbook->AddSprite(sp);
}

void Boss_HitEffect::Effect2()
{
	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2.f, WINCY / 2.f + 20 };
	_info._size = { 150.f, 150.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.15f;
	info.size = { 150.f, 150.f };
	info.start = 0;
	info.end = 2;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HitEffect2_1", tex, 656, 912, 64, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HitEffect2_2", tex, 736, 912, 64, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HitEffect2_3", tex, 816, 912, 64, 80);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HitEffect2_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HitEffect2_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HitEffect2_3");
	_flipbook->AddSprite(sp);

}
