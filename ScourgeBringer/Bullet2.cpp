#include "pch.h"
#include "Bullet2.h"
#include "TilemapObject.h"
#include "ElectroEffect_1.h"

Bullet2::Bullet2()
{
}

Bullet2::~Bullet2()
{
	Safe_Delete(_flipbook);
}

void Bullet2::Init()
{
	_flipbook = new FlipBook;
	_info._hp = 1;
	_info._size = { 30.f, 30.f };
	_info._flipX = false;
	_info._speed = 4.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.9f;
	info.size = { 80.f, 80.f };
	info.start = 0;
	info.end = 8;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet2_1", tex, 1696, 320, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet2_2", tex, 1728, 320, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet2_3", tex, 1760, 320, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet2_4", tex, 1792, 320, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet2_5", tex, 1824, 320, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet2_6", tex, 1856, 320, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet2_7", tex, 1888, 320, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet2_8", tex, 1920, 320, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet2_9", tex, 1952, 320, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet2_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet2_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet2_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet2_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet2_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet2_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet2_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet2_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet2_9");
	_flipbook->AddSprite(sp);
}

int Bullet2::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	_info._pos += _info._dir * _info._speed * deltaTime * 100;

	if (static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this))
		_info._hp = 0;

	if (_info._hp <= 0)
	{
		Object* elcEffect1_L = new ElectroEffect_1;
		elcEffect1_L->SetPos(_info._pos.x, _info._pos.y);
		elcEffect1_L->Init();
		elcEffect1_L->SetSize(50.f, 50.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_L);

		return OBJ_DEAD;
	}


	return OBJ_NOEVENT;
}

void Bullet2::Late_Update()
{
}

void Bullet2::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
