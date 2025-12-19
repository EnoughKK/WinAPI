#include "pch.h"
#include "Blood_Fly.h"
#include <random>

Blood_Fly::Blood_Fly()
{
}

Blood_Fly::~Blood_Fly()
{
	Safe_Delete(_flipbook);
}

void Blood_Fly::Init()
{
	_flipbook = new FlipBook;
	_info._hp = 1;
	_info._size = { 40.f, 40.f };
	_info._flipX = false;
	_info._speed = 400.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.6f;
	info.size = { 40.f, 40.f };
	info.start = 0;
	info.end = 5;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"BloodFly_1", tex, 1680, 128, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BloodFly_2", tex, 1696, 128, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BloodFly_3", tex, 1712, 128, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BloodFly_4", tex, 1728, 128, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BloodFly_5", tex, 1744, 128, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BloodFly_6", tex, 1760, 128, 16, 16);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BloodFly_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BloodFly_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BloodFly_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BloodFly_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BloodFly_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BloodFly_6");
	_flipbook->AddSprite(sp);

	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_int_distribution<int> dist(0, 360);
	_random_number = dist(gen);
}

int Blood_Fly::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	float g = 800.f;

	_sumTime += deltaTime;

	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

	if (!_isCome)
	{
		if (_sumTime == deltaTime) {
			float rad = (_random_number % 360) * PI / 180.f;
			_info._dir = { cosf(rad), sinf(rad) };
			_info._dir.Normalize();
		}
		_info._speed -= g * deltaTime;

		if (_info._speed <= 0.f) {
			_isCome = true;
			_info._speed = 0.f; 
		}
		else {
			_info._pos += _info._dir * _info._speed * deltaTime;
		}
	}
	else
	{
		Vector dir = player->GetPos() - _info._pos;
		dir.Normalize();

		_info._speed += g * deltaTime;

		_info._pos += dir * _info._speed * deltaTime;

		if (GET_SINGLE(CollisionManager)->OnlyCheck(player, this))
		{
			player->GetBlood() += 15; 
			_info._hp = 0;
		}
	}


	if (_info._hp <= 0)
	{
		return OBJ_DEAD;
	}

	return OBJ_NOEVENT;
}

void Blood_Fly::Late_Update()
{
}

void Blood_Fly::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
