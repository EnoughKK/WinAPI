#include "pch.h"
#include "Special_Energy.h"

Special_Energy::Special_Energy()
{
}

Special_Energy::~Special_Energy()
{
	Safe_Delete(_flipbook);
}

void Special_Energy::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 80.f,120.f };
	_info._flipX = false;
	_info._speed = 4000.f;
	_info._hp = 1;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.2;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 3;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEnergy_1", tex, 1536, 192, 32, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEnergy_2", tex, 1568, 192, 32, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEnergy_3", tex, 1600, 192, 32, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialEnergy_4", tex, 1632, 192, 32, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEnergy_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEnergy_2");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEnergy_3");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialEnergy_4");
	_flipbook->AddSprite(sp);
}

int Special_Energy::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	if (_info._hp <= 0)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Special_Energy::Late_Update()
{
}

void Special_Energy::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
