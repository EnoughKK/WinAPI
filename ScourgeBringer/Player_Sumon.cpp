#include "pch.h"
#include "Player_Sumon.h"

Player_Sumon::Player_Sumon()
{
}

Player_Sumon::~Player_Sumon()
{
    Safe_Delete(_flipbook);
}

void Player_Sumon::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 160.f, 600.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.9f;
	info.size = { 160.f, 600.f };
	info.start = 0;
	info.end = 8;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSumon_1", tex, 400, 1568, 64, 240);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSumon_2", tex, 464, 1568, 64, 240);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSumon_3", tex, 528, 1568, 64, 240);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSumon_4", tex, 592, 1568, 64, 240);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSumon_5", tex, 656, 1568, 64, 240);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSumon_6", tex, 720, 1568, 64, 240);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSumon_7", tex, 784, 1568, 64, 240);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSumon_8", tex, 848, 1568, 64, 240);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSumon_9", tex, 912, 1568, 64, 240);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSumon_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSumon_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSumon_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSumon_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSumon_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSumon_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSumon_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSumon_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSumon_9");
	_flipbook->AddSprite(sp);
}

int Player_Sumon::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.9f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Player_Sumon::Late_Update()
{
}

void Player_Sumon::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
