#include "pch.h"
#include "Boss_Potal.h"

Boss_Potal::Boss_Potal()
{
}

Boss_Potal::~Boss_Potal()
{
	Safe_Delete(_flipbook);
}

void Boss_Potal::Init()
{
	_sumTime = 0.f;
	_idx = 0;

	_flipbook = new FlipBook;

	_info._size = { 240.f,280.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 1.3f;
	info.size = { 240.f, 280.f };
	info.start = 0;
	info.end = 12;
	info.loop = true;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Door_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_1", tex, 0,     1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_2", tex, 96,    1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_3", tex, 192,   1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_4", tex, 288,   1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_5", tex, 384,   1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_6", tex, 480,   1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_7", tex, 576,   1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_8", tex, 672,   1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_9", tex, 768,   1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_10", tex, 864,  1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_11", tex, 960,  1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_12", tex, 1056, 1280, 96, 112);
	GET_SINGLE(ResourceManager)->CreateSprite(L"BossPotal_13", tex, 1152, 1280, 96, 112);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_1");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_2");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_3");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_4");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_5");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_6");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_7");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_9");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_10");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_11");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_12");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"BossPotal_13");
	_flipbook->AddSprite(sp);
}

int Boss_Potal::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	//if (_sumTime > 1.3f)
	//	return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Boss_Potal::Late_Update()
{
}

void Boss_Potal::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
