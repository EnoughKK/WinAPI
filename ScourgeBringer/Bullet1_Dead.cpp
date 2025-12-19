#include "pch.h"
#include "Bullet1_Dead.h"

Bullet1_Dead::Bullet1_Dead()
{
}

Bullet1_Dead::~Bullet1_Dead()
{
	Safe_Delete(_flipbook);
}

void Bullet1_Dead::Init()
{
	_flipbook = new FlipBook;
	_info._size = { 30.f, 30.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.5f;
	info.size = { _info._size.cy * 2, _info._size.cx * 2 };
	info.start = 0;
	info.end = 4;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1Dead_1", tex, 0, 192, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1Dead_2", tex, 32, 192, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1Dead_3", tex, 64, 192, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1Dead_4", tex, 96, 192, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1Dead_5", tex, 128, 192, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1Dead_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1Dead_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1Dead_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1Dead_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1Dead_5");
	_flipbook->AddSprite(sp);
}

int Bullet1_Dead::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.5f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Bullet1_Dead::Late_Update()
{
}

void Bullet1_Dead::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
