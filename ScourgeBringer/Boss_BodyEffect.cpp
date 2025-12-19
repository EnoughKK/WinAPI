#include "pch.h"
#include "Boss_BodyEffect.h"
#include "Boss.h"

Boss_BodyEffect::Boss_BodyEffect()
{
}

Boss_BodyEffect::~Boss_BodyEffect()
{
    Safe_Delete(_flipbook);
}

void Boss_BodyEffect::Init()
{
	_sumTime = 0.f;

	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { 280.f,200.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.2f;
	info.size = { 280.f,200.f };
	info.start = 0;
	info.end = 1;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_BodyEffect_1", tex, 0, 144, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_BodyEffect_2", tex, 0, 224, 112, 80);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_BodyEffect_3", tex, 0, 304, 112, 80);


	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_BodyEffect_1");
	//_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_BodyEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_BodyEffect_3");
	_flipbook->AddSprite(sp);
}

int Boss_BodyEffect::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		Vector pos = static_cast<Boss*>(GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front())->GetPos();
		_info._pos = pos;
	}

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.2f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Boss_BodyEffect::Late_Update()
{
}

void Boss_BodyEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
