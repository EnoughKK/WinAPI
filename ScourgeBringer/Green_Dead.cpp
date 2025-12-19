#include "pch.h"
#include "Green_Dead.h"

Green_Dead::Green_Dead()
{
}

Green_Dead::~Green_Dead()
{
	Safe_Delete(_flipbook);
}

void Green_Dead::Init()
{
	_flipbook = new FlipBook;
	_info._size = { 30.f, 30.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.4f;
	info.size = { _info._size.cy * 2, _info._size.cx * 2 };
	info.start = 0;
	info.end = 7;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"GreenDead_1", tex, 512, 432, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GreenDead_2", tex, 528, 432, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GreenDead_3", tex, 544, 432, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GreenDead_4", tex, 560, 432, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GreenDead_5", tex, 576, 432, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GreenDead_6", tex, 592, 432, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GreenDead_7", tex, 608, 432, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GreenDead_8", tex, 624, 432, 16, 16);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GreenDead_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GreenDead_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GreenDead_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GreenDead_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GreenDead_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GreenDead_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GreenDead_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GreenDead_8");
	_flipbook->AddSprite(sp);
}

int Green_Dead::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.4f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Green_Dead::Late_Update()
{
}

void Green_Dead::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
