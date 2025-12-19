#include "pch.h"
#include "BossHead.h"
#include "Boss.h"
#include "HeadSumon.h"

BossHead::BossHead()
{
}

BossHead::~BossHead()
{
}

void BossHead::Init()
{
	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { 120.f,120.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._hp = 10.f;
	
	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_Head");
}

int BossHead::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	if (_startSumon)
	{
		_SumonTime += deltaTime;

		if (_SumonTime > 0.4 && !_isSumon)
		{
			Object* sumon = new HeadSumon;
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

	switch (_chooseHead)
	{
	case Heads::Stand:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_Head");
		break;
	case Heads::Left:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_Head2");
		break;
	case Heads::Right:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_Head3");
		break;
	case Heads::Groggy:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_Head4");
		break;
	}
	
	if (_info._hp <= 0)
	{
		return OBJ_DEAD;
	}

	return OBJ_NOEVENT;
}

void BossHead::Late_Update()
{
}

void BossHead::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	if(!_startSumon)
		Super::Render(_renderTarget);

}

void BossHead::Release()
{
}

void BossHead::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_Head", tex, 0, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_Head2", tex, 96, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_Head3", tex, 144, 0, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_Head4", tex, 672, 0, 48, 48);
}
