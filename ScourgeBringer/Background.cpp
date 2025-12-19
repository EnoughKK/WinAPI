#include "pch.h"
#include "Background.h"
#include "Sprite.h"

Background::Background()
{
}

Background::Background(const wstring& key) : _key(key)
{
}

Background::~Background()
{
}

void Background::Init()
{
	_info._pos = { WINCX / 2 , WINCY / 2 };
	_info._size = { WINCX, WINCY };
	_info._flipX = false;

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(_key);

}

int Background::Update()
{


	return OBJ_NOEVENT;
}

void Background::Late_Update()
{
}

void Background::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}
