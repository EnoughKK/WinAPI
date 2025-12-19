#include "pch.h"
#include "RightHand.h"
#include "Bullet1.h"
#include "Bullet2.h"
#include "RHandSumon.h"

RightHand::RightHand()
{
}

RightHand::~RightHand()
{
}

void RightHand::Init()
{
	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { 120.f,120.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._hp = 10.f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_RightHand1");
}

int RightHand::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	if (_startSumon)
	{
		_SumonTime += deltaTime;

		if (_SumonTime > 0.7 && !_isSumon)
		{
			Object* sumon = new RHandSumon;
			sumon->SetPos(_info._pos.x, _info._pos.y);
			sumon->Init();
			GET_SINGLE(ObjectManager)->Add(EFFECT, sumon);
			_isSumon = true;
		}

		if (_SumonTime > 1.3f)
			_startSumon = false;
		else
			return OBJ_NOEVENT;
	}

	switch (_chooseHand)
	{
	case Hands::Stand :
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_RightHand1");
		break;
	case Hands::Up:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_RightHand2");
		break;
	case Hands::Side:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_RightHand3");
		break;
	case Hands::Attack:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_RightHand4");
		break;
	case Hands::Ready:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_RightHand5");
		break;
	case Hands::Hit:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_RightHand6");
		break;
	}
	
	if (_chooseHand == Hands::Side)
	{
		_info._angle = 90.f;
		_info._flipX = true;
	}
	else
	{
		_info._angle = 0.f;
		_info._flipX = false;
	}

	if (_info._hp <= 0)
	{
		return OBJ_DEAD;
	}

	return OBJ_NOEVENT;
}

void RightHand::Late_Update()
{
}

void RightHand::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	if (!_startSumon)
		Super::Render(_renderTarget);
}

void RightHand::Release()
{
}

void RightHand::CreateBullet(Vector dir, float angle)
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	_bulletDelay += deltaTime;

	if (_bulletDelay > 0.2f)
	{
		Object* bullet1 = new Bullet1();
		bullet1->Init();
		bullet1->SetDir(dir);
		bullet1->SetAngle(angle);
		bullet1->SetSize(30.f, 30.f);
		bullet1->SetPos(_info._pos.x, _info._pos.y);
		GET_SINGLE(ObjectManager)->Add(MONSTER_PROJECTILE, bullet1);

		_bulletDelay = 0.f;
	}
}

void RightHand::CreateBullet2(Vector dir)
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	_bulletDelay2 += deltaTime;

	if (_bulletDelay2 > 0.3f)
	{
		Object* bullet2 = new Bullet2();
		bullet2->Init();
		bullet2->SetDir(dir);
		bullet2->SetSize(30.f, 30.f);
		bullet2->SetPos(_info._pos.x, _info._pos.y);
		GET_SINGLE(ObjectManager)->Add(MONSTER_PROJECTILE, bullet2);

		_bulletDelay2 = 0.f;
	}
}

void RightHand::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_RightHand1", tex, 0, 528, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_RightHand2", tex, 240, 528, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_RightHand3", tex, 48, 384, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_RightHand4", tex, 144, 528, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_RightHand5", tex, 96, 528, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_RightHand6", tex, 192, 528, 48, 48);

}
