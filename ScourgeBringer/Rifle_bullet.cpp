#include "pch.h"
#include "Rifle_bullet.h"
#include "TilemapObject.h"
#include "Bullet_Dead.h"
#include "Boss.h"

Rifle_bullet::Rifle_bullet()
{
}

Rifle_bullet::~Rifle_bullet()
{
	Safe_Delete(_flipbook);
}

void Rifle_bullet::Init()
{
	_flipbook = new FlipBook;
	_info._hp = 1;
	_info._size = { 20.f, 20.f };
	_info._flipX = false;
	_info._speed = 8.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.2f;
	info.size = { _info._size.cx * 4, _info._size.cy * 4 };
	info.start = 0;
	info.end = 7;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Rifle_Bullet1", tex, 1408, 240, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Rifle_Bullet2", tex, 1440, 240, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Rifle_Bullet3", tex, 1472, 240, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Rifle_Bullet4", tex, 1504, 240, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Rifle_Bullet5", tex, 1536, 240, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Rifle_Bullet6", tex, 1568, 240, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Rifle_Bullet7", tex, 1600, 240, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Rifle_Bullet8", tex, 1632, 240, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Rifle_Bullet1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Rifle_Bullet2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Rifle_Bullet3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Rifle_Bullet4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Rifle_Bullet5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Rifle_Bullet6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Rifle_Bullet7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Rifle_Bullet8");
	_flipbook->AddSprite(sp);
}

int Rifle_bullet::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_info._pos += _info._dir * _info._speed * deltaTime * 100;

	if (static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this))
		_info._hp = 0;

	Collider();

	if (_info._hp <= 0)
	{
		Object* bullet_Dead = new Bullet_Dead;
		bullet_Dead->SetPos(_info._pos.x, _info._pos.y);
		bullet_Dead->SetAngle(_info._angle - 180);
		bullet_Dead->Init();
		GET_SINGLE(ObjectManager)->Add(EFFECT, bullet_Dead);

		return OBJ_DEAD;
	}


	return OBJ_NOEVENT;
}

void Rifle_bullet::Late_Update()
{
}

void Rifle_bullet::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Rifle_bullet::Collider()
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
