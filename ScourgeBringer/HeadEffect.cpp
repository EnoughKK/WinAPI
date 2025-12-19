#include "pch.h"
#include "HeadEffect.h"
#include "Boss.h"
#include "BossHead.h"

HeadEffect::HeadEffect()
{
}

HeadEffect::~HeadEffect()
{
	Safe_Delete(_flipbook);
}

void HeadEffect::Init()
{
	switch (_chooseHead)
	{
	case Heads::Stand:
		StandFlipbook();
		break;
	case Heads::Left:
		LeftFlipbook();
		break;
	case Heads::Right:
		RightFlipbook();
		break;
	case Heads::Groggy:
		GroggyFlipbook();
		break;
	}
}

int HeadEffect::Update()
{
	if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		Object* head = static_cast<Boss*>(GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front())->GetHead();
		_info._pos = head->GetPos();

		if (_chooseHead != static_cast<BossHead*>(head)->GetHead())
			return OBJ_DEAD;
	}

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.3f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void HeadEffect::Late_Update()
{
}

void HeadEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void HeadEffect::StandFlipbook()
{
	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { 120.f,120.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.3f;
	info.size = { 120.f,120.f };
	info.start = 0;
	info.end = 2;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadStandEffect_1", tex, 48, 48, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadStandEffect_2", tex, 48, 96, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadStandEffect_3", tex, 48, 0, 48, 48);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadStandEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadStandEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadStandEffect_3");
	_flipbook->AddSprite(sp);
}

void HeadEffect::LeftFlipbook()
{
	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { 120.f,120.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.3f;
	info.size = { 120.f,120.f };
	info.start = 0;
	info.end = 2;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadLeftEffect_1", tex, 96, 48, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadLeftEffect_2", tex, 96, 96, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadLeftEffect_3", tex, 96, 0, 48, 48);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadLeftEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadLeftEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadLeftEffect_3");
	_flipbook->AddSprite(sp);
}

void HeadEffect::RightFlipbook()
{
	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { 120.f,120.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.3f;
	info.size = { 120.f,120.f };
	info.start = 0;
	info.end = 2;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadRightEffect_1", tex, 144, 48, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadRightEffect_2", tex, 144, 96, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"HeadRightEffect_3", tex, 144, 0, 48, 48);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadRightEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadRightEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"HeadRightEffect_3");
	_flipbook->AddSprite(sp);
}

void HeadEffect::GroggyFlipbook()
{
	_flipbook = new FlipBook;

	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { 120.f,120.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.3f;
	info.size = { 120.f,120.f };
	info.start = 0;
	info.end = 2;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HeadEffect_1", tex, 672, 48, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HeadEffect_2", tex, 672, 96, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_HeadEffect_3", tex, 672, 0, 48, 48);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HeadEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HeadEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_HeadEffect_3");
	_flipbook->AddSprite(sp);
}


