#include "pch.h"
#include "Player_Hit.h"

Player_Hit::Player_Hit()
{
}

Player_Hit::~Player_Hit()
{
	Safe_Delete(_flipbook);
}

void Player_Hit::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 240.f, 180.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.5f;
	info.size = { 240.f, 180.f };
	info.start = 0;
	info.end = 4;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerHit_1", tex, 1184, 1376, 128, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerHit_2", tex, 1328, 1376, 128, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerHit_3", tex, 1472, 1376, 128, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerHit_4", tex, 1616, 1376, 128, 96);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerHit_5", tex, 1760, 1376, 128, 96);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerHit_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerHit_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerHit_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerHit_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerHit_5");
	_flipbook->AddSprite(sp);
}

int Player_Hit::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.5f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Player_Hit::Late_Update()
{
}

void Player_Hit::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
