#include "pch.h"
#include "HeadSumon.h"

HeadSumon::HeadSumon()
{
}

HeadSumon::~HeadSumon()
{
    Safe_Delete(_flipbook);
}

void HeadSumon::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 120.f,120.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.9f;
	info.size = { 120.f,120.f };
	info.start = 0;
	info.end = 8;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadSumon_1", tex, 192, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadSumon_2", tex, 240, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadSumon_3", tex, 288, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadSumon_4", tex, 336, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadSumon_5", tex, 384, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadSumon_6", tex, 432, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadSumon_7", tex, 480, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadSumon_8", tex, 528, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadSumon_9", tex, 576, 0, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadSumon_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadSumon_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadSumon_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadSumon_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadSumon_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadSumon_6");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadSumon_7");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadSumon_8");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadSumon_9");
	_flipbook->AddSprite(sp);
}

int HeadSumon::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.9f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void HeadSumon::Late_Update()
{
}

void HeadSumon::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
