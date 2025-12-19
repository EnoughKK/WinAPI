#include "pch.h"
#include "SmashEffect.h"
#include "Boss.h"
#include "Rifle_bullet.h"
#include "HitSmash.h"

SmashEffect::SmashEffect()
{
}

SmashEffect::~SmashEffect()
{
	Safe_Delete(_flipbook);
}

void SmashEffect::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 180.f, 200.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.2f;
	info.size = { 125.f, 150.f };
	info.start = 0;
	info.end = 1;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Smash_1", tex, 304, 1152, 80, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Smash_2", tex, 400, 1152, 80, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Smash_3", tex, 496, 1152, 80, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Smash_4", tex, 592, 1152, 80, 96);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Smash_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Smash_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Smash_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Smash_4");
	_flipbook->AddSprite(sp);


	POINT TempMousePos = GET_SINGLE(InputManager)->GetMousePos();
	Vector MousePos = { (float)TempMousePos.x, (float)TempMousePos.y };

	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();
	
	if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		Object* boss = GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front();

		if (GET_SINGLE(CollisionManager)->OnlyCheck(this, boss))
		{
			if (GET_SINGLE(ObjectManager)->GetObjectList(PLAYER))
			{
				static_cast<Boss*>(boss)->HitEffect(player->GetPos());
			
				boss->CalcHp(-(player->GetFinalAtk()));

				Vector dir = boss->GetPos() - player->GetPos();
				dir.Normalize();

				boss->SetSmashHIt(true, dir);

				if (boss->GetMark())
				{
					Object* hitSmash = new HitSmash;
					hitSmash->SetPos(boss->GetPos().x, boss->GetPos().y);
					hitSmash->Init();
					GET_SINGLE(ObjectManager)->Add(EFFECT, hitSmash);
				}
			}

		}
	}

	{
		const vector<Object*>* mosterList = GET_SINGLE(ObjectManager)->GetObjectList(MONSTER);

		for (auto mons : (*mosterList))
		{
			if (GET_SINGLE(CollisionManager)->OnlyCheck(mons, this))
			{
				mons->MonsterHitEffect(player->GetPos());
				mons->CalcHp(-(player->GetFinalAtk()));
				
				Vector dir = mons->GetPos() - player->GetPos();
				dir.Normalize();

				mons->SetSmashHIt(true, dir);

				if (mons->GetMark())
				{
					Object* hitSmash = new HitSmash;
					hitSmash->SetPos(mons->GetPos().x, mons->GetPos().y);
					hitSmash->Init();
					GET_SINGLE(ObjectManager)->Add(EFFECT, hitSmash);
				}
			}
		}
	}

	{
		const vector<Object*>* projectileList = GET_SINGLE(ObjectManager)->GetObjectList(MONSTER_PROJECTILE);
		bool ishit = false;
		for (auto prt : (*projectileList))
		{
			if (GET_SINGLE(CollisionManager)->OnlyCheck(prt, this))
			{
				prt->SetHp(0);

				float attckAngle = atan2((MousePos.y - player->GetPos().y), (MousePos.x - player->GetPos().x)) * 180.f / PI;
				Vector dir = { (MousePos.x - player->GetPos().x), (MousePos.y - player->GetPos().y) };
				dir.Normalize();

				Object* rifle = new Rifle_bullet;
				rifle->SetPos(prt->GetPos().x, prt->GetPos().y);
				rifle->SetDir(dir);
				rifle->SetAngle(attckAngle);
				rifle->SetSize(30.f, 30.f);
				rifle->Init();
				GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, rifle);
				ishit = true;

				Object* hitSmash = new HitSmash;
				hitSmash->SetPos(prt->GetPos().x, prt->GetPos().y);
				hitSmash->Init();
				GET_SINGLE(ObjectManager)->Add(EFFECT, hitSmash);
			}
		}

		if(ishit)
			GET_SINGLE(SceneManager)->Stop(0.2f);
	}
	
}

int SmashEffect::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.2f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void SmashEffect::Late_Update()
{
}

void SmashEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
