#include "pch.h"
#include "Bullet_Dead.h"

Bullet_Dead::Bullet_Dead()
{
}

Bullet_Dead::~Bullet_Dead()
{
	Safe_Delete(_flipbook);
}

void Bullet_Dead::Init()
{
	_flipbook = new FlipBook;
	_info._size = { 8.f, 8.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.2f;
	info.size = { _info._size.cy * 2, _info._size.cx * 2 };
	info.start = 0;
	info.end = 1;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet_Dead2", tex, 480, 192, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet_Dead3", tex, 512, 192, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet_Dead2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet_Dead3");
	_flipbook->AddSprite(sp);
}

int Bullet_Dead::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.2f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Bullet_Dead::Late_Update()
{
}

void Bullet_Dead::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
