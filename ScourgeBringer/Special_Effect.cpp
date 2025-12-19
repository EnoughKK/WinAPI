#include "pch.h"
#include "Special_Effect.h"

Special_Effect::Special_Effect()
{
}

Special_Effect::~Special_Effect()
{
    Safe_Delete(_flipbook);
}

void Special_Effect::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 400.f,400.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.2;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 3;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	//GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEffect_1", tex, 0, 1360, 144, 144);
	//GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEffect_2", tex, 144, 1360, 144, 144);
	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEffect_3", tex, 288, 1360, 144, 144);
	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEffect_4", tex, 432, 1360, 144, 144);
	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEffect_5", tex, 576, 1360, 144, 144);
	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEffect_6", tex, 720, 1360, 144, 144);

	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEffect_1");
	//_flipbook->AddSprite(sp);
	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEffect_2");
	//_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEffect_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEffect_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEffect_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEffect_6");
	_flipbook->AddSprite(sp);
}

int Special_Effect::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.2f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Special_Effect::Late_Update()
{
}

void Special_Effect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
