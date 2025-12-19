#include "pch.h"
#include "Bullet1.h"
#include "TilemapObject.h"
#include "Bullet1_Dead.h"

Bullet1::Bullet1()
{
}

Bullet1::~Bullet1()
{
	Safe_Delete(_flipbook);
}

void Bullet1::Init()
{
	_flipbook = new FlipBook;
	_info._hp = 1;
	_info._size = { 30.f, 30.f };
	_info._flipX = false;
	_info._speed = 5.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.8f;
	info.size = { 100.f, 70.f};
	info.start = 0;
	info.end = 7;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1_1", tex, 736, 800, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1_2", tex, 768, 800, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1_3", tex, 800, 800, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1_4", tex, 832, 800, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1_5", tex, 864, 800, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1_6", tex, 896, 800, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1_7", tex, 928, 800, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet1_8", tex, 960, 800, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet1_8");
	_flipbook->AddSprite(sp);

}

int Bullet1::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	_info._pos += _info._dir * _info._speed * deltaTime * 100;

	if (static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this))
		_info._hp = 0;

	if (_info._hp <= 0)
	{
		Object* bullet1_Dead = new Bullet1_Dead;
		bullet1_Dead->SetPos(_info._pos.x, _info._pos.y);
		bullet1_Dead->Init();
		GET_SINGLE(ObjectManager)->Add(EFFECT, bullet1_Dead);

		return OBJ_DEAD;
	}
		

	return OBJ_NOEVENT;
}

void Bullet1::Late_Update()
{
}

void Bullet1::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
