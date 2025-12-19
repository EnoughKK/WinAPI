#include "pch.h"
#include "MonsterDead.h"

MonsterDead::MonsterDead()
{
}

MonsterDead::~MonsterDead()
{
	Safe_Delete(_flipbook);
}

void MonsterDead::Init()
{
	_flipbook = new FlipBook;
	_info._size = { 80.f, 48.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.45f;
	info.size = { _info._size.cx * 2.5f, _info._size.cy * 2.5f };
	info.start = 0;
	info.end = 8;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_Dead1", tex, 0, 224, 80, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_Dead2", tex, 80, 224, 80, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_Dead3", tex, 160, 224, 80, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_Dead4", tex, 240, 224, 80, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_Dead5", tex, 320, 224, 80, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_Dead6", tex, 400, 224, 80, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_Dead7", tex, 480, 224, 80, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_Dead8", tex, 560, 224, 80, 48);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Monster_Dead9", tex, 640, 224, 80, 48);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_Dead1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_Dead2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_Dead3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_Dead4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_Dead5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_Dead6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_Dead7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_Dead8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"Monster_Dead9");
	_flipbook->AddSprite(sp);
}

int MonsterDead::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.45f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void MonsterDead::Late_Update()
{
}

void MonsterDead::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
