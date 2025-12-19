#include "pch.h"
#include "Bee.h"
#include "TilemapObject.h"
#include "Player.h"
#include "Bullet1.h"
#include "MonsterDead.h"
#include "Monster_Sumon.h"
#include "Blood_Fly.h"
#include "Green_Bullet.h"

Bee::Bee()
{
}

Bee::~Bee()
{
}

void Bee::Init()
{
	_info._size = { 40.f,40.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._atk = 1.0f;
	_info._maxHp = 3.f;
	_info._hp = 3.f;
	_info._dir = { 1.f, 0.f };
	_sumTime = 2.f;

	if (GET_SINGLE(ResourceManager)->GetFlipbook(L"Bee_Idle") == nullptr)
		SetFlipbook();

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Bee_Idle");
}

int Bee::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_info._phinix)
	{
		_info._phinixDelay += deltaTime;

		if (_info._phinixDelay > 0.3f)
		{
			_info._phinix = false;
			_info._phinixDelay = 0.f;
		}
	}

	if (_sumTime > 3.0f && (player->GetPos() - _info._pos).Length() < 400.f)
	{
		if (!_attackStart)
		{
			_attackStart = true;
		}
	}

	if (_attackStart)
		Attack();

	if (_info._smashHit && (!_attackStart || _attackTime < 0.5f))
	{
		SmashHit();
		_attackStart = false;
		_sumTime = 2.f;
	}

	if (_info._smashHit && _attackStart)
		_info._smashHit = false;

	if (!_info._smashHit && !_attackStart)
		Move();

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

void Bee::Late_Update()
{
}

void Bee::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Bee::Release()
{
}

void Bee::Move()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

	Vector dir = (player->GetPos() - _info._pos);
	dir.Normalize();

	if ((player->GetPos() - _info._pos).Length() > 200.f)
	{
		_info._pos += dir * _info._speed * deltaTime * 30;
	}

	if (player->GetPos().x - _info._pos.x > 0)
		_info._flipX = false;
	else
		_info._flipX = true;

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Bee_Idle");
}

void Bee::Attack()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_attackTime += deltaTime;

	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

	Vector dir = (_dest - _info._pos);
	dir.Normalize();

	if (_attackTime < 0.1f)
	{
		_info._isMark = true;
		_dest = player->GetPos();
		_attckAngle = atan2((_dest.y - _info._pos.y), (_dest.x - _info._pos.x)) * 180.f / PI;
	}


	if (_attackTime > 0.1f)
	{
		float offsetAngle = 0.f;
		float finalAngle = _attckAngle + offsetAngle;

		_attackDelay += deltaTime;

		float rad = finalAngle * PI / 180.f;

		Vector finalDir;
		finalDir.x = cosf(rad);
		finalDir.y = sinf(rad);
		finalDir.Normalize();

		if (_attackDelay > 0.1 && _attackCnt < 1)
		{
			Object* bullet = new Green_Bullet;
			bullet->SetPos(_info._pos.x, _info._pos.y);
			bullet->SetDir(finalDir);
			bullet->SetAngle(finalAngle);
			bullet->Init();
			bullet->SetSpeed(3.f);
			GET_SINGLE(ObjectManager)->Add(MONSTER_PROJECTILE, bullet);

			_attackCnt++;
			_attackDelay = 0.f;
		}
	}

	//if (!_motionPlay)
	//{
	//	_idx = 0;
	//	_motionPlay = true;
	//}

	//_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Octo_Attack");

	if (_attackTime > 0.3f)
	{
		_attackDelay = 0.f;
		_attackTime = 0.f;
		_sumTime = 0.f;
		_idx = 0;
		_attackStart = false;
		_motionPlay = false;
		_attackCnt = 0;
	}
}

void Bee::SmashHit()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	float g = 1000.f;

	_smashSpeed -= g * deltaTime;

	_info._pos += _info._dir * _smashSpeed * deltaTime;

	if (_smashSpeed <= 0.f)
	{
		_info._smashHit = false;
		_smashSpeed = 600.f;
	}
}

void Bee::TileCollision()
{
	static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this);
}

void Bee::SetFlipbook()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_8", L"Sprite\\Common\\common_8.png");
	IdleFlipbook();
	AttackFlipbook();
}

void Bee::IdleFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Bee_Idle", _idle);

	info.duration = 0.8f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 7;
	info.loop = true;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"BeeIdle_1", tex, 0, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BeeIdle_2", tex, 32, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BeeIdle_3", tex, 64, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BeeIdle_4", tex, 96, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BeeIdle_5", tex, 128, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BeeIdle_6", tex, 160, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BeeIdle_7", tex, 192, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BeeIdle_8", tex, 224, 672, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BeeIdle_1");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BeeIdle_2");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BeeIdle_3");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BeeIdle_4");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BeeIdle_5");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BeeIdle_6");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BeeIdle_7");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BeeIdle_8");
	_idle->AddSprite(sp);
}

void Bee::AttackFlipbook()
{
}
