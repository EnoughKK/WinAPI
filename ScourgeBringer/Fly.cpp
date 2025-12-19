#include "pch.h"
#include "Fly.h"
#include "TilemapObject.h"

Fly::Fly()
{
}

Fly::~Fly()
{
}

void Fly::Init()
{
	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { 30.f,30.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._atk = 1.0f;
	_info._maxHp = 5.f;
	_info._hp = 5.f;
	_info._dir = { 1.f, 0.f };

	SetFlipbook();

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Fly_Idle");
}

int Fly::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	TileCollision();

	if (_info._hp <= 0)
	{


		return OBJ_DEAD;
	}

	return OBJ_NOEVENT;
}

void Fly::Late_Update()
{
}

void Fly::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Fly::Release()
{
}

void Fly::SetFlipbook()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_8", L"Sprite\\Common\\common_8.png");
	IdleFlipbook();
}

void Fly::IdleFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	// ¼­ÀÖ±â
	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Fly_Idle", _idle);

	info.duration = 0.9f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 8;
	info.loop = true;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"FlyIdle_1", tex, 832, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"FlyIdle_2", tex, 864, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"FlyIdle_3", tex, 896, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"FlyIdle_4", tex, 928, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"FlyIdle_5", tex, 960, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"FlyIdle_6", tex, 992, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"FlyIdle_7", tex, 1024, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"FlyIdle_8", tex, 1056, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"FlyIdle_9", tex, 1088, 96, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"FlyIdle_1");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"FlyIdle_2");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"FlyIdle_3");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"FlyIdle_4");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"FlyIdle_5");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"FlyIdle_6");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"FlyIdle_7");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"FlyIdle_8");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"FlyIdle_9");
	_idle->AddSprite(sp);
}

void Fly::TileCollision()
{
	static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this);
}
