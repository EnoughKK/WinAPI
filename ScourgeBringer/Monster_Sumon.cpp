#include "pch.h"
#include "Monster_Sumon.h"

Monster_Sumon::Monster_Sumon()
{
}

Monster_Sumon::~Monster_Sumon()
{
    Safe_Delete(_flipbook);
}

void Monster_Sumon::Init()
{
	_sumTime = 0.f;

	_flipbook = new FlipBook;

	_info._size = { 40.f, 40.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.8f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 15;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_1", tex, 752, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_2", tex, 784, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_3", tex, 816, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_4", tex, 848, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_5", tex, 880, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_6", tex, 912, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_7", tex, 944, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_8", tex, 976, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_9", tex, 1008, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_10", tex, 1040, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_11", tex, 1072, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_12", tex, 1104, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_13", tex, 1136, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_14", tex, 1168, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_15", tex, 1200, 224, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MonsterSumon_16", tex, 1232, 224, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_9");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_10");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_11");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_12");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_13");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_14");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_15");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MonsterSumon_16");
	_flipbook->AddSprite(sp);

}

int Monster_Sumon::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.8f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Monster_Sumon::Late_Update()
{
}

void Monster_Sumon::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
