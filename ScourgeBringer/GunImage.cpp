#include "pch.h"
#include "GunImage.h"

GunImage::GunImage()
{
}

GunImage::~GunImage()
{
}

void GunImage::Init()
{
	_info._pos = { 65.f, WINCY / 2 + 257.f };
	_info._size = { 45.f, 45.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"GunImage");
}

int GunImage::Update()
{
	return OBJ_NOEVENT;
}

void GunImage::Late_Update()
{
}

void GunImage::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}

void GunImage::Release()
{
}

void GunImage::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

	GET_SINGLE(ResourceManager)->CreateSprite(L"GunImage", tex, 388, 38, 23, 23);
}
