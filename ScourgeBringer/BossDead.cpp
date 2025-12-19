#include "pch.h"
#include "BossDead.h"

BossDead::BossDead()
{
}

BossDead::~BossDead()
{
	Safe_Delete(_flipbook);
}

void BossDead::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 200.f,200.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 1.0f;
	info.size = { 200.f,200.f };
	info.start = 0;
	info.end = 9;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_1", tex, 0, 560, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_2", tex, 64, 560, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_3", tex, 128, 560, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_4", tex, 192, 560, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_5", tex, 256, 560, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_6", tex, 320, 560, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_7", tex, 384, 560, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_8", tex, 448, 560, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_9", tex, 512, 560, 64, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDead_10", tex, 576, 560, 64, 64);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_9");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDead_10");
	_flipbook->AddSprite(sp);
}

int BossDead::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 1.0f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void BossDead::Late_Update()
{
}

void BossDead::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
