#include "pch.h"
#include "ElectroEffect_1.h"

ElectroEffect_1::ElectroEffect_1()
{
}

ElectroEffect_1::~ElectroEffect_1()
{
	Safe_Delete(_flipbook);
}

void ElectroEffect_1::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 80.f,80.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.6f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 5;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"ElectroEffect1_1", tex, 1488, 208, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ElectroEffect1_2", tex, 1520, 208, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ElectroEffect1_3", tex, 1552, 208, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ElectroEffect1_4", tex, 1584, 208, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ElectroEffect1_5", tex, 1616, 208, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ElectroEffect1_6", tex, 1648, 208, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ElectroEffect1_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ElectroEffect1_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ElectroEffect1_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ElectroEffect1_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ElectroEffect1_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ElectroEffect1_6");
	_flipbook->AddSprite(sp);
}

int ElectroEffect_1::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.7f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void ElectroEffect_1::Late_Update()
{
}

void ElectroEffect_1::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
