#include "pch.h"
#include "Shotgun_Bullet.h"
#include "TilemapObject.h"
#include "ShotGunDead.h"
#include "Boss.h"

Shotgun_Bullet::Shotgun_Bullet()
{
}

Shotgun_Bullet::~Shotgun_Bullet()
{
	Safe_Delete(_flipbook);
}

void Shotgun_Bullet::Init()
{
	_flipbook = new FlipBook;
	_info._hp = 1;
	_info._size = { 40.f, 40.f };
	_info._flipX = false;
	_info._speed = 8.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.2f;
	info.size = { 80.f, 60.f };
	info.start = 0;
	info.end = 7;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Bullet1", tex, 672, 1056, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Bullet2", tex, 704, 1056, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Bullet3", tex, 736, 1056, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Bullet4", tex, 768, 1056, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Bullet5", tex, 800, 1056, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Bullet6", tex, 832, 1056, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Bullet7", tex, 864, 1056, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"ShotGun_Bullet8", tex, 896, 1056, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Bullet1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Bullet2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Bullet3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Bullet4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Bullet5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Bullet6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Bullet7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"ShotGun_Bullet8");
	_flipbook->AddSprite(sp);
}

int Shotgun_Bullet::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_sumTime += deltaTime;

	Super::Flipbook_Update();

	_info._pos += _info._dir * _info._speed * deltaTime * 100;

	if (static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this))
		_info._hp = 0;

	Collider();

	if (_sumTime > 0.2f)
	{
		Vector bPos = _info._pos + (_info._dir * 10.f);
		_shotGunDead = new ShotGunDead;
		_shotGunDead->SetPos(bPos.x, bPos.y);
		_shotGunDead->SetAngle(_info._angle);
		_shotGunDead->Init();
		GET_SINGLE(ObjectManager)->Add(EFFECT, _shotGunDead);

		return OBJ_DEAD;
	}
		

	if (_info._hp <= 0)
	{
		Vector bPos = _info._pos + (_info._dir * 10.f);
		_shotGunDead = new ShotGunDead;
		_shotGunDead->SetPos(bPos.x, bPos.y);
		_shotGunDead->SetAngle(_info._angle);
		_shotGunDead->Init();
		GET_SINGLE(ObjectManager)->Add(EFFECT, _shotGunDead);

		return OBJ_DEAD;
	}
		

	return OBJ_NOEVENT;
}

void Shotgun_Bullet::Late_Update()
{
}

void Shotgun_Bullet::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Shotgun_Bullet::Collider()
{
	if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		Object* boss = GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front();

		if (GET_SINGLE(CollisionManager)->OnlyCheck(this, boss))
		{
			if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
			{
				Object* player = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front();

				static_cast<Boss*>(boss)->HitEffect(player->GetPos());

				boss->CalcHp(-1);
				_info._hp = 0;
			}
		}
	}

	if (!GET_SINGLE(ObjectManager)->GetObjectList(MONSTER)->empty())
	{
		const vector<Object*>* monsters = GET_SINGLE(ObjectManager)->GetObjectList(MONSTER);

		for (auto monster : (*monsters))
		{
			if (GET_SINGLE(CollisionManager)->OnlyCheck(this, monster))
			{
				Object* player = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front();

				monster->MonsterHitEffect(player->GetPos());

				monster->CalcHp(-1);
				_info._hp = 0;
			}
		}
	}

	if (!GET_SINGLE(ObjectManager)->GetObjectList(SETMONSTER)->empty())
	{
		const vector<Object*>* monsters = GET_SINGLE(ObjectManager)->GetObjectList(SETMONSTER);

		for (auto monster : (*monsters))
		{
			if (GET_SINGLE(CollisionManager)->OnlyCheck(this, monster))
			{
				Object* player = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front();

				monster->MonsterHitEffect(player->GetPos());

				monster->CalcHp(-(player->GetFinalAtk()));
				_info._hp = 0;
			}
		}
	}
}
