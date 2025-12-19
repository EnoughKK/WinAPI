#include "pch.h"
#include "Spore.h"
#include "TilemapObject.h"
#include "Bullet1.h"
#include "MonsterDead.h"
#include "Monster_Sumon.h"
#include "Blood_Fly.h"

Spore::Spore()
{
}

Spore::~Spore()
{
}

void Spore::Init()
{
	_info._size = { 40.f,40.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 3.f;
	_info._atk = 1.0f;
	_info._maxHp = 3.f;
	_info._hp = 3.f;
	_info._dir = { 0.f, -1.f };
	_sumTime = 2.0f;

	if (GET_SINGLE(ResourceManager)->GetFlipbook(L"Spore_Idle") == nullptr)
		SetFlipbook();

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Spore_Idle");
}

int Spore::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

	_sumTime += deltaTime;

	Super::Flipbook_Update();

	if (_info._phinix)
	{
		_info._phinixDelay += deltaTime;

		if (_info._phinixDelay > 0.3f)
		{
			_info._phinix = false;
			_info._phinixDelay = 0.f;
		}
	}

	Move();

	if (abs(player->GetPos().x - _info._pos.x) < 1.f)
		_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Spore_Idle");

	if (_sumTime > 4.0f)
	{
		if (!_attackStart)
		{
			_idx = 0;
			_attackStart = true;
			_attackDelay = 0.4f;
		}

		Attack();

		if (_sumTime > 5.0f)
		{
			_attackDelay = 0.f;
			_sumTime = 0.f;
			_idx = 0;
			_attackStart = false;
		}
			
	}
		

	TileCollision();

	if (_info._hp <= 0)
	{
		Object* monsterDead = new MonsterDead;
		monsterDead->SetPos(_info._pos.x, _info._pos.y);
		monsterDead->Init();
		GET_SINGLE(ObjectManager)->Add(EFFECT, monsterDead);

		Object* blood_Fly = new Blood_Fly;
		blood_Fly->SetPos(_info._pos.x, _info._pos.y);
		blood_Fly->Init();
		GET_SINGLE(ObjectManager)->Add(EFFECT, blood_Fly);

		blood_Fly = new Blood_Fly;
		blood_Fly->SetPos(_info._pos.x, _info._pos.y);
		blood_Fly->Init();
		blood_Fly->SetSpeed(300.f);
		GET_SINGLE(ObjectManager)->Add(EFFECT, blood_Fly);

		return OBJ_DEAD;
	}

	return OBJ_NOEVENT;
}

void Spore::Late_Update()
{
}

void Spore::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Spore::Release()
{
}

void Spore::Move()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();



	if (abs(player->GetPos().x - _info._pos.x) > 1.f)
	{
		if (player->GetPos().x - _info._pos.x > 0)
			_info._pos.x += _info._speed * deltaTime * 30;
		else
			_info._pos.x -= _info._speed * deltaTime * 30;
	}

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Spore_Move");
}

void Spore::Attack()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_attackDelay += deltaTime;

	if (_attackDelay > 0.4)
	{
		_info._dir = { 0.f, -1.f };

		Object* bullet = new Bullet1();
		bullet->Init();
		bullet->SetDir(_info._dir);

		if (_info._dir.y == -1)
			bullet->SetAngle(-90);
		else
			bullet->SetAngle(90);

		bullet->SetSize(30.f, 30.f);
		bullet->SetPos(_info._pos.x, _info._pos.y);
		GET_SINGLE(ObjectManager)->Add(MONSTER_PROJECTILE, bullet);

		_attackDelay = 0.f;
	}

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Spore_Atk");
}

void Spore::SetFlipbook()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_8", L"Sprite\\Common\\common_8.png");
	IdleFlipbook();
	MoveFlipbook();
	AttackFlipbook();
}

void Spore::IdleFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Spore_Idle", _idle);

	info.duration = 0.4f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 3;
	info.loop = true;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Idle1", tex, 0,  96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Idle2", tex, 32, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Idle3", tex, 64, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Idle4", tex, 96, 96, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Idle1");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Idle2");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Idle3");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Idle4");
	_idle->AddSprite(sp);
}

void Spore::MoveFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Spore_Move", _idle);

	info.duration = 0.4f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 3;
	info.loop = true;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Move1", tex, 128, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Move2", tex, 160, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Move3", tex, 192, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Move4", tex, 224, 96, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Move1");
	_idle->AddSprite(sp);
	
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Move2");
	_idle->AddSprite(sp);
	
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Move3");
	_idle->AddSprite(sp);
	
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Move4");
	_idle->AddSprite(sp);
}

void Spore::AttackFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Spore_Atk", _idle);

	info.duration = 0.5f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 4;
	info.loop = true;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Atk1", tex, 256, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Atk2", tex, 288, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Atk3", tex, 320, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Atk4", tex, 352, 96, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Spore_Atk5", tex, 384, 96, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Atk1");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Atk2");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Atk3");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Atk4");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Spore_Atk5");
	_idle->AddSprite(sp);
}

void Spore::TileCollision()
{
	static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this);
}
