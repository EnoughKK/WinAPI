#include "pch.h"
#include "HitSmash.h"

HitSmash::HitSmash()
{
}

HitSmash::~HitSmash()
{
	Safe_Delete(_flipbook);
}

void HitSmash::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 200.f, 240.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.5f;
	info.size = { 200.f, 240.f };
	info.start = 0;
	info.end = 4;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"HitSmash_1", tex, 1248, 1232, 96, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HitSmash_2", tex, 1344, 1232, 96, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HitSmash_3", tex, 1440, 1232, 96, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HitSmash_4", tex, 1536, 1232, 96, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HitSmash_5", tex, 1632, 1232, 96, 96);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HitSmash_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HitSmash_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HitSmash_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HitSmash_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HitSmash_5");
	_flipbook->AddSprite(sp);

	switch (rand() % 2)
	{
	case 0:
		GET_SINGLE(SoundManager)->Play(L"Smash1");
		break;
	case 1:
		GET_SINGLE(SoundManager)->Play(L"Smash2");
		break;
	}
}

int HitSmash::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.5f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void HitSmash::Late_Update()
{
}

void HitSmash::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
