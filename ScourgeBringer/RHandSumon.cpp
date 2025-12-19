#include "pch.h"
#include "RHandSumon.h"

RHandSumon::RHandSumon()
{
}

RHandSumon::~RHandSumon()
{
    Safe_Delete(_flipbook);
}

void RHandSumon::Init()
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

	GET_SINGLE(ResourceManager)->CreateSprite(L"RHandSumon_1", tex, 288, 528, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RHandSumon_2", tex, 336, 528, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RHandSumon_3", tex, 384, 528, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RHandSumon_4", tex, 432, 528, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RHandSumon_5", tex, 480, 528, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RHandSumon_6", tex, 528, 528, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RHandSumon_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RHandSumon_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RHandSumon_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RHandSumon_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RHandSumon_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RHandSumon_6");
	_flipbook->AddSprite(sp);
}

int RHandSumon::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.6f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void RHandSumon::Late_Update()
{
}

void RHandSumon::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);
}
