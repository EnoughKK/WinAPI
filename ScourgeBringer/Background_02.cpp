#include "pch.h"
#include "Background_02.h"

Background_02::Background_02()
{
}

Background_02::~Background_02()
{
}

void Background_02::Init()
{
	_info._pos = { WINCX / 2 , WINCY / 2 };
	_info._size = { WINCX, WINCY };
	_info._flipX = false;

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Background_02");
}

int Background_02::Update()
{
	return OBJ_NOEVENT;
}

void Background_02::Late_Update()
{
}

void Background_02::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
