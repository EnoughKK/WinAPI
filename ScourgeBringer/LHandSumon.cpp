#include "pch.h"
#include "LHandSumon.h"

LHandSumon::LHandSumon()
{
}

LHandSumon::~LHandSumon()
{
    Safe_Delete(_flipbook);
}

void LHandSumon::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 120.f,120.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.6f;
	info.size = { 120.f,120.f };
	info.start = 0;
	info.end = 5;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"LHandSumon_1", tex, 288, 384, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LHandSumon_2", tex, 336, 384, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LHandSumon_3", tex, 384, 384, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LHandSumon_4", tex, 432, 384, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LHandSumon_5", tex, 480, 384, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LHandSumon_6", tex, 528, 384, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LHandSumon_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LHandSumon_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LHandSumon_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LHandSumon_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LHandSumon_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LHandSumon_6");
	_flipbook->AddSprite(sp);
}

int LHandSumon::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.6f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void LHandSumon::Late_Update()
{
}

void LHandSumon::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
