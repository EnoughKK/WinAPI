#include "pch.h"
#include "PotalEffect.h"

PotalEffect::PotalEffect()
{
}

PotalEffect::~PotalEffect()
{
	Safe_Delete(_flipbook);
}

void PotalEffect::Init()
{
	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2.f, WINCY / 2.f + 10.f };
	_info._size = { 240.f, 200.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 2.1f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 20;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_1", tex, 0, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_2", tex, 96, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_3", tex, 192, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_4", tex, 288, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_5", tex, 384, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_6", tex, 480, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_7", tex, 576, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_8", tex, 672, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_9", tex, 768, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_10", tex, 864, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_11", tex, 960, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_12", tex, 1056, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_13", tex, 1152, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_14", tex, 1248, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_15", tex, 1344, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_16", tex, 1440, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_17", tex, 1536, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_18", tex, 1632, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_19", tex, 1728, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_20", tex, 1824, 1824, 96, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PotalEffect_21", tex, 1920, 1824, 96, 80);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_6");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_7");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_8");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_9");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_10");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_11");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_12");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_13");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_14");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_15");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_16");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_17");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_18");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_19");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_20");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PotalEffect_21");
	_flipbook->AddSprite(sp);

}

int PotalEffect::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 2.1f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void PotalEffect::Late_Update()
{
}

void PotalEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
