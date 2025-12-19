#include "pch.h"
#include "MarkEffect.h"
#include "Boss.h"

MarkEffect::MarkEffect()
{
}

MarkEffect::~MarkEffect()
{
    Safe_Delete(_flipbook);
}

void MarkEffect::Init()
{
	_flipbook = new FlipBook;

	_info._size = { 40.f,40.f };
	_info._flipX = false;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.7f;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 6;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_1", tex, 768, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_2", tex, 784, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_3", tex, 800, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_4", tex, 816, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_5", tex, 832, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_6", tex, 848, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_7", tex, 864, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_8", tex, 880, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_9", tex, 896, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_10", tex, 912, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_11", tex, 928, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_12", tex, 944, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_13", tex, 960, 208, 16, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"MarkEffect_14", tex, 976, 208, 16, 16);

	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_1");
	//_flipbook->AddSprite(sp);

	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_2");
	//_flipbook->AddSprite(sp);

	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_3");
	//_flipbook->AddSprite(sp);

	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_4");
	//_flipbook->AddSprite(sp);

	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_5");
	//_flipbook->AddSprite(sp);

	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_6");
	//_flipbook->AddSprite(sp);

	//sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_7");
	//_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_8");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_9");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_10");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_11");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_12");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_13");
	_flipbook->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"MarkEffect_14");
	_flipbook->AddSprite(sp);

}

int MarkEffect::Update()
{
	//if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	//{
	//	_info._pos = static_cast<Boss*>(GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front())->GetHead()->GetPos();
	//	_info._pos.y -= 30.f;
	//}

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	if (_sumTime > 0.7f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void MarkEffect::Late_Update()
{
}

void MarkEffect::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
