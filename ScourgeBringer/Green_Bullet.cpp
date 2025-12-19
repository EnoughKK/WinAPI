#include "pch.h"
#include "Green_Bullet.h"
#include "TilemapObject.h"
#include "Green_Dead.h"

Green_Bullet::Green_Bullet()
{
}

Green_Bullet::~Green_Bullet()
{
	Safe_Delete(_flipbook);
}

void Green_Bullet::Init()
{
	_flipbook = new FlipBook;
	_info._hp = 1;
	_info._size = { 30.f, 30.f };
	_info._flipX = false;
	_info._speed = 5.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.7f;
	info.size = { 60.f, 60.f };
	info.start = 0;
	info.end = 6;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Green_Bullet1", tex, 896, 432, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Green_Bullet2", tex, 928, 432, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Green_Bullet3", tex, 960, 432, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Green_Bullet4", tex, 992, 432, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Green_Bullet5", tex, 1024, 432, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Green_Bullet6", tex, 1056, 432, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Green_Bullet7", tex, 1088, 432, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Green_Bullet1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Green_Bullet2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Green_Bullet3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Green_Bullet4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Green_Bullet5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Green_Bullet6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Green_Bullet7");
	_flipbook->AddSprite(sp);
}

int Green_Bullet::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	_info._pos += _info._dir * _info._speed * deltaTime * 100;

	if (static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this))
		_info._hp = 0;

	if (_info._hp <= 0)
	{
		Object* bullet_Dead = new Green_Dead;
		bullet_Dead->SetPos(_info._pos.x, _info._pos.y);
		bullet_Dead->Init();
		GET_SINGLE(ObjectManager)->Add(EFFECT, bullet_Dead);

		return OBJ_DEAD;
	}


	return OBJ_NOEVENT;
}

void Green_Bullet::Late_Update()
{
}

void Green_Bullet::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
