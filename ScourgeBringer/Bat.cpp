#include "pch.h"
#include "Bat.h"
#include "TilemapObject.h"
#include "MarkEffect.h"
#include "Player.h"
#include "MonsterDead.h"
#include "Monster_Sumon.h"
#include "Blood_Fly.h"

Bat::Bat()
{
}

Bat::~Bat()
{
}

void Bat::Init()
{
	_info._size = { 35.f,35.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._atk = 1.0f;
	_info._maxHp = 3.f;
	_info._hp = 3.f;
	_info._dir = { 1.f, 0.f };
	_sumTime = 3.8f;

	if (GET_SINGLE(ResourceManager)->GetFlipbook(L"Bat_Idle") == nullptr)
		SetFlipbook();

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Bat_Idle");
}

int Bat::Update()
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

	if (_sumTime > 4.0f && (player->GetPos() - _info._pos).Length() < 250.f)
	{
		if (!_attackStart)
		{
			_attackStart = true;
			_info._isMark = true;

			Object* markEffect = new MarkEffect;
			markEffect->SetPos(_info._pos.x, _info._pos.y - 40.f);
			markEffect->Init();
			GET_SINGLE(ObjectManager)->Add(EFFECT, markEffect);

			_dest = player->GetPos();
		}
	}

	if (_attackStart)
		Attack();
	
	if (_info._smashHit && (!_attackStart || _attackTime < 0.7f))
	{
		SmashHit();
		_attackStart = false;
		_sumTime = 0.f;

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
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Bat_Idle");
		}

		_sumTime = 2.f;
		_idx = 0;
		_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Bat_Stun");
	}

	if(!_info._smashHit && !_attackStart && !_isStun)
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

void Bat::Late_Update()
{
}

void Bat::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Bat::Release()
{
}

void Bat::Move()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

	Vector dir = (player->GetPos() - _info._pos);
	dir.Normalize();

	if ((player->GetPos() - _info._pos).Length() > 80.f)
	{
		_info._pos += dir * _info._speed * deltaTime * 30;
	}

	if (player->GetPos().x - _info._pos.x > 0)
		_info._flipX = false;
	else
		_info._flipX = true;

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Bat_Idle");
}

void Bat::Attack()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_attackTime += deltaTime;

	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

	Vector dir = (_dest - _info._pos);
	dir.Normalize();

	if (_attackTime < 0.7f)
	{
		_startPos = _info._pos;
	}

	if (_attackTime > 0.7f)
	{
		AttackCollision();
		_info._isMark = false;

		if (!_motionPlay)
		{
			_idx = 0;
			_motionPlay = true;
		}

		_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Bat_Attack");

		if ((_dest - _startPos).Length() > 250.f)
		{
			if ((_startPos - _info._pos).Length() < 250.f)
			{
				_info._pos += dir * _attackSpeed * deltaTime * 100;
			}
		}
		else
		{
			if ((_dest - _info._pos).Length() > 2.f)
			{
				_info._pos += dir * _attackSpeed * deltaTime * 100;
			}
		}

		if (static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this))
			_attackSpeed = 0;
		
		if(_attackTime > 1.4f)
		{
			_attackDelay = 0.f;
			_attackTime = 0.f;
			_sumTime = 0.f;
			_idx = 0;
			_attackStart = false;
			_motionPlay = false;
			_attackSpeed = 6.f;
		}
	}

	
}

void Bat::SmashHit()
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

void Bat::SetFlipbook()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_8", L"Sprite\\Common\\common_8.png");
	IdleFlipbook();
	AttackFlipbook();
	StunFlipbook();
}

void Bat::IdleFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	// 서있기
	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Bat_Idle", _idle);

	info.duration = 0.7f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 6;
	info.loop = true;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"BatIdle_1", tex, 1504, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatIdle_2", tex, 1536, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatIdle_3", tex, 1568, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatIdle_4", tex, 1600, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatIdle_5", tex, 1632, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatIdle_6", tex, 1664, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatIdle_7", tex, 1696, 672, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatIdle_1");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatIdle_2");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatIdle_3");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatIdle_4");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatIdle_5");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatIdle_6");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatIdle_7");
	_idle->AddSprite(sp);
}

void Bat::AttackFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	// 서있기
	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Bat_Attack", _idle);

	info.duration = 0.9f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 8;
	info.loop = true;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"BatAttack_1", tex, 1728, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatAttack_2", tex, 1760, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatAttack_3", tex, 1792, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatAttack_4", tex, 1824, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatAttack_5", tex, 1856, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatAttack_6", tex, 1888, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatAttack_7", tex, 1920, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatAttack_8", tex, 1952, 672, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BatAttack_9", tex, 1984, 672, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatAttack_1");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatAttack_2");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatAttack_3");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatAttack_4");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatAttack_5");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatAttack_6");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatAttack_7");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatAttack_8");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BatAttack_9");
	_idle->AddSprite(sp);
}

void Bat::StunFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_8");

	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Bat_Stun", _idle);

	info.duration = 0.1f;
	info.size = { _info._size.cx * 2, _info._size.cy * 2 };
	info.start = 0;
	info.end = 0;
	info.loop = true;

	_idle->SetInfo(info);

	GET_SINGLE(ResourceManager)->CreateSprite(L"Bat_Stun1", tex, 2016, 672, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Bat_Stun1");
	_idle->AddSprite(sp);
}

void Bat::TileCollision()
{
	static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this);

}

void Bat::AttackCollision()
{
	Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetPlayer());

	if (GET_SINGLE(CollisionManager)->OnlyCheck(player, this))
	{
		if (!player->GetUnHit())
		{
			GET_SINGLE(Camera)->StartShake(0.2f, Strength::Middle);
			GET_SINGLE(SceneManager)->Stop(0.2f);
			player->GetUnHit() = true;
			player->CalcHp(-1);
		}
	}
		
}
