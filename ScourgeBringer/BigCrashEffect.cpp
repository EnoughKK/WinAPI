#include "pch.h"
#include "BigCrashEffect.h"

BigCrashEffect::BigCrashEffect()
{
}

BigCrashEffect::~BigCrashEffect()
{
	Safe_Delete(_flipbook);
}

void BigCrashEffect::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 250.f,250.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 1.1f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 10;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_1",  tex, 80, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_2",  tex, 0, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_3",  tex, 160, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_4",  tex, 240, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_5",  tex, 320, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_6",  tex, 400, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_7",  tex, 480, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_8",  tex, 560, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_9",  tex, 640, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_10", tex, 720, 0, 80, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BigCrashEffect_11", tex, 800, 0, 80, 80);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_8");
	_flipbook->AddSprite(sp);
	
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_9");
	_flipbook->AddSprite(sp);
	
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_10");
	_flipbook->AddSprite(sp);
	
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BigCrashEffect_11");
	_flipbook->AddSprite(sp);
}

int BigCrashEffect::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.7f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void BigCrashEffect::Late_Update()
{
}

void BigCrashEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
