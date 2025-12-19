#include "pch.h"
#include "Door_Effect.h"

Door_Effect::Door_Effect()
{
}

Door_Effect::~Door_Effect()
{
}

void Door_Effect::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 40.f,120.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.9f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 8;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Door_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"DoorEffect_1", tex, 128, 48, 16, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"DoorEffect_2", tex, 112, 48, 16, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"DoorEffect_3", tex, 96, 48, 16, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"DoorEffect_4", tex, 80, 48, 16, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"DoorEffect_5", tex, 64, 48, 16, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"DoorEffect_6", tex, 48, 48, 16, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"DoorEffect_7", tex, 32, 48, 16, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"DoorEffect_8", tex, 16, 48, 16, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"DoorEffect_9", tex, 0, 48, 16, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"DoorEffect_9");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"DoorEffect_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"DoorEffect_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"DoorEffect_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"DoorEffect_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"DoorEffect_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"DoorEffect_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"DoorEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"DoorEffect_1");
	_flipbook->AddSprite(sp);
}

int Door_Effect::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.9f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Door_Effect::Late_Update()
{
}

void Door_Effect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
