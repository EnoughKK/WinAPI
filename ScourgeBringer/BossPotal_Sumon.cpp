#include "pch.h"
#include "BossPotal_Sumon.h"

BossPotal_Sumon::BossPotal_Sumon()
{
}

BossPotal_Sumon::~BossPotal_Sumon()
{
	Safe_Delete(_flipbook);
}

void BossPotal_Sumon::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 240.f,280.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 1.9f;
	info.size = { 240.f, 280.f };
	info.start = 0;
	info.end = 18;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Door_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_1", tex,  0,   1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_2", tex,  96,  1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_3", tex,  192, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_4", tex,  288, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_5", tex,  384, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_6", tex,  480, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_7", tex,  576, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_8", tex,  672, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_9", tex,  768, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_10", tex, 864, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_11", tex, 960, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_12", tex, 1056,1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_13", tex, 1152, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_14", tex, 1248, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_15", tex, 1344, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_16", tex, 1440, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_17", tex, 1536, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_18", tex, 1632, 1168, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotalSumon_19", tex, 1728,1168, 96, 112);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_6");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_7");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_8");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_9");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_10");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_11");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_12");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_13");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_14");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_15");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_16");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_17");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_18");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotalSumon_19");
	_flipbook->AddSprite(sp);
}

int BossPotal_Sumon::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 1.9f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void BossPotal_Sumon::Late_Update()
{
}

void BossPotal_Sumon::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
