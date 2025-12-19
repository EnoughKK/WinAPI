#include "pch.h"
#include "GoroSprite.h"

GoroSprite::GoroSprite()
{
}

GoroSprite::~GoroSprite()
{
}

void GoroSprite::Init()
{
	_info._size = { 96.f, 80.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._hp = 1.f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Goro_Image");
}

int GoroSprite::Update()
{
	if (_info._hp <= 0)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void GoroSprite::Late_Update()
{
}

void GoroSprite::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void GoroSprite::Release()
{
}

void GoroSprite::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Goro_Image", tex, 48, 1880, 48, 40);
}
