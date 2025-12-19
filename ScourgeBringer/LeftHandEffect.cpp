#include "pch.h"
#include "LeftHandEffect.h"
#include "Boss.h"
#include "LeftHand.h"

LeftHandEffect::LeftHandEffect()
{
}

LeftHandEffect::~LeftHandEffect()
{
	Safe_Delete(_flipbook);
}

void LeftHandEffect::Init()
{
	switch (_chooseHand)
	{
	case Hands::Stand:
		StandFlipbook();
		break;
	case Hands::Up :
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
	}
	else
	{
		_info._angle = 0.f;
	}
}

int LeftHandEffect::Update()
{
	if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		Object* leftHand = static_cast<Boss*>(GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front())->GetLeftHand();
		_info._pos = leftHand->GetPos();

		if(_chooseHand != static_cast<LeftHand*>(leftHand)->GetHand())
			return OBJ_DEAD;
	}

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.3f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void LeftHandEffect::Late_Update()
{
}

void LeftHandEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void LeftHandEffect::StandFlipbook()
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

	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandEffect_1", tex, 0, 432, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandEffect_2", tex, 0, 480, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandEffect_3", tex, 0, 384, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandEffect_3");
	_flipbook->AddSprite(sp);
}

void LeftHandEffect::UpFlipbook()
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

	GET_SINGLE(ResourceManager)->CreateSprite(L"UpHandEffect_1", tex, 240, 432, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"UpHandEffect_2", tex, 240, 480, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"UpHandEffect_3", tex, 240, 384, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"UpHandEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"UpHandEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"UpHandEffect_3");
	_flipbook->AddSprite(sp);
}

void LeftHandEffect::SideFlipbook()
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

	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandSideEffect_1", tex, 48, 432, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandSideEffect_2", tex, 48, 480, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandSideEffect_3", tex, 48, 384, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandSideEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandSideEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandSideEffect_3");
	_flipbook->AddSprite(sp);
}

void LeftHandEffect::AttackFlipbook()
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

	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandAttackEffect_1", tex, 144, 432, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandAttackEffect_2", tex, 144, 480, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandAttackEffect_3", tex, 144, 384, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandAttackEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandAttackEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandAttackEffect_3");
	_flipbook->AddSprite(sp);
}

void LeftHandEffect::ReadyFlipbook()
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

	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandReadyEffect_1", tex, 96, 432, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandReadyEffect_2", tex, 96, 480, 48, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"LeftHandReadyEffect_3", tex, 96, 384, 48, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandReadyEffect_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandReadyEffect_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"LeftHandReadyEffect_3");
	_flipbook->AddSprite(sp);
}
