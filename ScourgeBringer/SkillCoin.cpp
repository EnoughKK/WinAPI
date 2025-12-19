#include "pch.h"
#include "SkillCoin.h"

SkillCoin::SkillCoin()
{
}

SkillCoin::~SkillCoin()
{
}

void SkillCoin::Init()
{
	_info._pos = { WINCX - 57, WINCY - 45.f };
	_info._size = { 33.f, 33.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"SkillCoin_Ui");
}

int SkillCoin::Update()
{
	return OBJ_NOEVENT;
}

void SkillCoin::Late_Update()
{
}

void SkillCoin::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}

void SkillCoin::Release()
{
}

void SkillCoin::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"SkillCoin_Ui", tex, 1686, 796, 12, 12);
}
