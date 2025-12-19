#include "pch.h"
#include "SkillNumber.h"

SkillNumber::SkillNumber()
{
}

SkillNumber::~SkillNumber()
{
}

void SkillNumber::Init()
{
	_info._pos = { WINCX - 90.f, WINCY - 42.f };
	_info._size = { 16.f, 32.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"ZeroNumber_Ui");
}

int SkillNumber::Update()
{
	return OBJ_NOEVENT;
}

void SkillNumber::Late_Update()
{
}

void SkillNumber::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}

void SkillNumber::Release()
{
}

void SkillNumber::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"ZeroNumber_Ui", tex, 1645, 761, 5, 10);
}
