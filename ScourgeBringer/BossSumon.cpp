#include "pch.h"
#include "BossSumon.h"

BossSumon::BossSumon()
{
}

BossSumon::~BossSumon()
{
	Safe_Delete(_flipbook);
}

void BossSumon::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 280.f,200.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 1.3f;
	info.size = { 280.f,200.f };
	info.start = 0;
	info.end = 12;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_1", tex, 336, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_2", tex, 448, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_3", tex, 560, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_4", tex, 672, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_5", tex, 784, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_6", tex, 896, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_7", tex, 1008, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_8", tex, 1120, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_9", tex, 1232, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_10", tex, 1344, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_11", tex, 1456, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_12", tex, 1568, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossSumon_13", tex, 1680, 144, 112, 80);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_6");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_7");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_8");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_9");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_10");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_11");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_12");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossSumon_13");
	_flipbook->AddSprite(sp);
}

int BossSumon::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 1.3f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void BossSumon::Late_Update()
{
}

void BossSumon::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
