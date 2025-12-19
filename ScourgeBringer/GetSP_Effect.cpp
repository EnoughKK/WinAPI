#include "pch.h"
#include "GetSP_Effect.h"

GetSP_Effect::GetSP_Effect()
{
}

GetSP_Effect::~GetSP_Effect()
{
	Safe_Delete(_flipbook);
}

void GetSP_Effect::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 80.f,160.f };
	_info._flipX = false;
	_info._speed = 4000.f;
	_info._hp = 1;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.4;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 7;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"GetSPEffect_1", tex, 1312, 176, 32, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GetSPEffect_2", tex, 1344, 176, 32, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GetSPEffect_3", tex, 1376, 176, 32, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GetSPEffect_4", tex, 1408, 176, 32, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GetSPEffect_5", tex, 1440, 176, 32, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GetSPEffect_6", tex, 1472, 176, 32, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GetSPEffect_7", tex, 1504, 176, 32, 64);
	GET_SINGLE(ResourceManager)->CreateSprite(L"GetSPEffect_8", tex, 1536, 176, 32, 64);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GetSPEffect_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GetSPEffect_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GetSPEffect_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GetSPEffect_4");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GetSPEffect_5");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GetSPEffect_6");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GetSPEffect_7");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"GetSPEffect_8");
	_flipbook->AddSprite(sp);

}

int GetSP_Effect::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.4f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void GetSP_Effect::Late_Update()
{
}

void GetSP_Effect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
