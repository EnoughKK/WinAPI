#include "pch.h"
#include "RightHandEffect.h"
#include "Boss.h"
#include "RightHand.h"

RightHandEffect::RightHandEffect()
{
}

RightHandEffect::~RightHandEffect()
{
	Safe_Delete(_flipbook);
}

void RightHandEffect::Init()
{
	switch (_chooseHand)
	{
	case Hands::Stand:
		StandFlipbook();
		break;
	case Hands::Up:
		UpFlipbook();
		break;
	case Hands::Side:
		SideFlipbook();
		break;
	case Hands::Attack:
		AttackFlipbook();
		break;
	case Hands::Ready:
		ReadyFlipbook();
		break;
	case Hands::Hit:
		AttackFlipbook();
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
}

int RightHandEffect::Update()
{
	if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		Object* rightHand = static_cast<Boss*>(GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front())->GetRightHand();
		_info._pos = rightHand->GetPos();

		if (_chooseHand != static_cast<RightHand*>(rightHand)->GetHand())
			return OBJ_DEAD;
	}

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.3f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void RightHandEffect::Late_Update()
{
}

void RightHandEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void RightHandEffect::StandFlipbook()
{
	_flipbook = new FlipBook;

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

	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandEffect_1", tex, 0, 576, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandEffect_2", tex, 0, 624, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandEffect_3", tex, 0, 528, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandEffect_3");
	_flipbook->AddSprite(sp);
}

void RightHandEffect::UpFlipbook()
{
	_flipbook = new FlipBook;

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

	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandUp_1", tex, 240, 576, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandUp_2", tex, 240, 624, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandUp_3", tex, 240, 528, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandUp_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandUp_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandUp_3");
	_flipbook->AddSprite(sp);
}

void RightHandEffect::SideFlipbook()
{
	_flipbook = new FlipBook;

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

	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandSideEffect_1", tex, 48, 432, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandSideEffect_2", tex, 48, 480, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandSideEffect_3", tex, 48, 384, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandSideEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandSideEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandSideEffect_3");
	_flipbook->AddSprite(sp);
}

void RightHandEffect::AttackFlipbook()
{
	_flipbook = new FlipBook;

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

	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandAttackEffect_1", tex, 144, 576, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandAttackEffect_2", tex, 144, 624, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandAttackEffect_3", tex, 144, 528, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandAttackEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandAttackEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandAttackEffect_3");
	_flipbook->AddSprite(sp);
}

void RightHandEffect::ReadyFlipbook()
{
	_flipbook = new FlipBook;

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

	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandReadyEffect_1", tex, 96, 576, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandReadyEffect_2", tex, 96, 624, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"RightHandReadyEffect_3", tex, 96, 528, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandReadyEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandReadyEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"RightHandReadyEffect_3");
	_flipbook->AddSprite(sp);
}
