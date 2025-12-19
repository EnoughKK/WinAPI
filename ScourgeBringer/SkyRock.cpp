#include "pch.h"
#include "SkyRock.h"

SkyRock::SkyRock()
{
}

SkyRock::~SkyRock()
{
}

void SkyRock::Init()
{
	_info._pos = { WINCX / 2 , WINCY / 2 - 200.f };
	_info._size = { 150.f, 300.f };
	_info._flipX = false;

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"SkyRock");
}

int SkyRock::Update()
{
	return OBJ_NOEVENT;
}

void SkyRock::Late_Update()
{
}

void SkyRock::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
