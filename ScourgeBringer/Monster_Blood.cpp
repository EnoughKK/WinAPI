#include "pch.h"
#include "Monster_Blood.h"

Monster_Blood::Monster_Blood()
{
}

Monster_Blood::~Monster_Blood()
{
    Safe_Delete(_flipbook);
}

void Monster_Blood::Init()
{
    _sumTime = 0.f;

	_flipbook = new FlipBook;

	_info._size = { 40.f, 40.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.8f;
	info.size = { _info._size.cx *2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 7;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_HitEffect_1", tex, 96, 1776, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_HitEffect_2", tex, 192, 1776, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_HitEffect_3", tex, 284, 1776, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_HitEffect_4", tex, 380, 1776, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_HitEffect_5", tex, 476, 1776, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_HitEffect_6", tex, 572, 1776, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_HitEffect_7", tex, 668, 1776, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_HitEffect_8", tex, 764, 1776, 80, 80);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_HitEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_HitEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_HitEffect_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_HitEffect_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_HitEffect_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_HitEffect_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_HitEffect_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_HitEffect_8");
	_flipbook->AddSprite(sp);
}

int Monster_Blood::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.7f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Monster_Blood::Late_Update()
{
}

void Monster_Blood::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
