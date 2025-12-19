#include "pch.h"
#include "Octopus.h"
#include "TilemapObject.h"
#include "MarkEffect.h"
#include "Player.h"
#include "Bullet1.h"
#include "MonsterDead.h"
#include "Monster_Sumon.h"
#include "Blood_Fly.h"

Octopus::Octopus()
{
}

Octopus::~Octopus()
{
}

void Octopus::Init()
{
	_info._size = { 40.f,40.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._atk = 1.0f;
	_info._maxHp = 3.f;
	_info._hp = 3.f;
	_info._dir = { 1.f, 0.f };
	_sumTime = 3.8f;

	if(GET_SINGLE(ResourceManager)->GetFlipbook(L"Octo_Idle") == nullptr)
		SetFlipbook();

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Octo_Idle");
}

int Octopus::Update()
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

	if (_sumTime > 4.0f && (player->GetPos() - _info._pos).Length() < 500.f)
	{
		if (!_attackStart)
		{
			_attackStart = true;

			Object* markEffect = new MarkEffect;
			markEffect->SetPos(_info._pos.x, _info._pos.y - 40.f);
			markEffect->Init();
			GET_SINGLE(ObjectManager)->Add(EFFECT, markEffect);

		}
	}

	if (_attackStart)
		Attack();

	if (_info._smashHit && (!_attackStart || _attackTime < 0.7f))
	{
		SmashHit();
		_attackStart = false;
		_sumTime = 2.f;

		if (_info._isMark)
		{
			_info._isMark = false;
			_isStun = true;
			GET_SINGLE(SceneManager)->Stop(0.2f);
		}
			
	}

	if (_info._smashHit && _attackStart && _attackTime > 0.7f)
		_info._smashHit = false;

	if (_isStun)
	{
		_stunDelay += deltaTime;

		if (_stunDelay > 1.5f)
		{
			_isStun = false;
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Octo_Idle");
		}

		_sumTime = 2.f;
		_idx = 0;
		_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Octo_Stun");
	}

	if (!_info._smashHit && !_attackStart && !_isStun)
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

void Octopus::Late_Update()
{
}

void Octopus::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Octopus::Release()
{
}

void Octopus::Move()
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

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Octo_Idle");
}

void Octopus::Attack()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_attackTime += deltaTime;

	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

	Vector dir = (_dest - _info._pos);
	dir.Normalize();

	if (_attackTime < 0.7f)
	{
		_info._isMark = true;
		_dest = player->GetPos();
		_attckAngle = atan2((_dest.y - _info._pos.y), (_dest.x - _info._pos.x)) * 180.f / PI;
	}
		

	if (_attackTime > 0.7f)
	{
		_info._isMark = false;
		float offsetAngle = 10.f - (_attackCnt * 10.f);
		float finalAngle = _attckAngle + offsetAngle;

		_attackDelay += deltaTime;

		float rad = finalAngle * PI / 180.f;

		Vector finalDir;
		finalDir.x = cosf(rad);
		finalDir.y = sinf(rad);
		finalDir.Normalize();

		if (_attackDelay > 0.1 && _attackCnt < 3)
		{
			Object* bullet = new Bullet1;
			bullet->SetPos(_info._pos.x, _info._pos.y);
			bullet->SetDir(finalDir);
			bullet->SetAngle(finalAngle);
			bullet->Init();
			bullet->SetSpeed(5.f);
			GET_SINGLE(ObjectManager)->Add(MONSTER_PROJECTILE, bullet);

			_attackCnt++;
			_attackDelay = 0.f;
		}
	}

	if (!_motionPlay)
	{
		_idx = 0;
		_motionPlay = true;
	}

	//_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Octo_Attack");

	if (_attackTime > 1.4f)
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

void Octopus::SmashHit()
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

void Octopus::SetFlipbook()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_8", L"Sprite\\Common\\common_8.png");
	IdleFlipbook();
	AttackFlipbook();
	StunFlipbook();
}

void Octopus::IdleFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Octo_Idle", _idle);

	info.duration = 0.4f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 3;
	info.loop = true;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Idle1", tex, 0, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Idle2", tex, 32, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Idle3", tex, 64, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Idle4", tex, 96, 0, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Idle1");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Idle2");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Idle3");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Idle4");
	_idle->AddSprite(sp);

}

void Octopus::AttackFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Octo_Attack", _idle);

	info.duration = 0.4f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 4;
	info.loop = false;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Attack1", tex, 128, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Attack2", tex, 160, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Attack3", tex, 192, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Attack4", tex, 224, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Attack5", tex, 256, 0, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Attack1");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Attack2");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Attack3");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Attack4");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Attack5");
	_idle->AddSprite(sp);
}

void Octopus::StunFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Octo_Stun", _idle);

	info.duration = 0.1f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 0;
	info.loop = false;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"Octo_Stun1", tex, 320, 0, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Octo_Stun1");
	_idle->AddSprite(sp);
}

void Octopus::TileCollision()
{
	static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this);
}
