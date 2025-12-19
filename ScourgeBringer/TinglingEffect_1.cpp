#include "pch.h"
#include "TinglingEffect_1.h"

TinglingEffect_1::TinglingEffect_1()
{
}

TinglingEffect_1::~TinglingEffect_1()
{
	Safe_Delete(_flipbook);
}

void TinglingEffect_1::Init()
{
	_flipbook = new FlipBook;

	//_info._size = { 420.f,280.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.3f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 2;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"TinglingEffect_1_1", tex, 0, 1104, 112, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"TinglingEffect_1_2", tex, 400, 1104, 80, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"TinglingEffect_1_3", tex, 520, 1104, 64, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TinglingEffect_1_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TinglingEffect_1_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"TinglingEffect_1_3");
	_flipbook->AddSprite(sp);
}

int TinglingEffect_1::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.3f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void TinglingEffect_1::Late_Update()
{
}

void TinglingEffect_1::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
