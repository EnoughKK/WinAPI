#include "pch.h"
#include "Boss_Door.h"

Boss_Door::Boss_Door()
{
}

Boss_Door::~Boss_Door()
{
}

void Boss_Door::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 200.f,80.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 2.2f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 21;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Door_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_1", tex, 0, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_2", tex, 80, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_3", tex, 160, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_4", tex, 240, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_5", tex, 320, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_6", tex, 400, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_7", tex, 480, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_8", tex, 560, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_9", tex, 640, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_10", tex, 720, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_11", tex, 800, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_12", tex, 880, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_13", tex, 960, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_14", tex, 1040, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_15", tex, 1120, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_16", tex, 1200, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_17", tex, 1280, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_18", tex, 1360, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_19", tex, 1440, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_20", tex, 1520, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_21", tex, 1600, 384, 80, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossDoor_22", tex, 1680, 384, 80, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_6");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_7");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_8");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_9");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_10");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_11");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_12");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_13");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_14");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_15");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_16");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_17");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_18");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_19");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_20");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_21");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossDoor_22");
	_flipbook->AddSprite(sp);

	GET_SINGLE(SoundManager)->Play(L"OpenDoor");

}

int Boss_Door::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;


	return OBJ_NOEVENT;
}

void Boss_Door::Late_Update()
{
}

void Boss_Door::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
