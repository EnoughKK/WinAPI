#include "pch.h"
#include "GunBackground.h"

GunBackground::GunBackground()
{
}

GunBackground::~GunBackground()
{
}

void GunBackground::Init()
{
	_info._pos = { 65.f, WINCY / 2 + 250.f };
	_info._size = { 60.f, 60.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"GunBackground");
}

int GunBackground::Update()
{
	return OBJ_NOEVENT;
}

void GunBackground::Late_Update()
{
}

void GunBackground::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}

void GunBackground::Release()
{
}

void GunBackground::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"GunBackground", tex, 1612, 774, 26, 26);
}
