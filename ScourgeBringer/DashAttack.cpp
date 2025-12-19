#include "pch.h"
#include "DashAttack.h"
#include "Boss.h"

DashAttack::DashAttack()
{
}

DashAttack::~DashAttack()
{
	Safe_Delete(_flipbook);
}

void DashAttack::Init()
{
	_sumTime = 0.f;

	_flipbook = new FlipBook;

	_info._size = { 170.f / 2, 170.f / 2 };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.3f;
	info.size = { 160.f, 60.f };
	info.start = 0;
	info.end = 2;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"IdleSwordAtk_1_1", tex, 0, 96, 48, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"IdleSwordAtk_1_2", tex, 48, 96, 48, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"IdleSwordAtk_1_3", tex, 96, 96, 48, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"IdleSwordAtk_1_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"IdleSwordAtk_1_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"IdleSwordAtk_1_3");
	_flipbook->AddSprite(sp);
}

int DashAttack::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	Collision();

	if (_sumTime > 0.3f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void DashAttack::Late_Update()
{
}

void DashAttack::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void DashAttack::Collision()
{
	if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		Object* boss = GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front();

		if (GET_SINGLE(CollisionManager)->OnlyCheck(this, boss))
		{
			if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
			{
				Object* player = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front();

				if (!boss->GetPhinix())
				{
					static_cast<Boss*>(boss)->HitEffect(player->GetPos());

					boss->CalcHp(-(player->GetFinalAtk()));

					boss->SetPhinix(true);
				}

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

				if (!monster->GetPhinix())
				{
					monster->MonsterHitEffect(player->GetPos());

					monster->CalcHp(-(player->GetFinalAtk()));

					monster->SetPhinix(true);
				}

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

				if (!monster->GetPhinix())
				{
					monster->MonsterHitEffect(player->GetPos());

					monster->CalcHp(-(player->GetFinalAtk()));

					monster->SetPhinix(true);
				}

			}
		}
	}
}
