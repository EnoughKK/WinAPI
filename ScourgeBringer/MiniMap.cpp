#include "pch.h"
#include "MiniMap.h"

MiniMap::MiniMap()
{
}

MiniMap::~MiniMap()
{
}

void MiniMap::Init()
{
	_info._pos = { WINCX - 100.f, 100.f };
	_info._size = { 150.f, 150.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MiniMap");
}

int MiniMap::Update()
{
	return OBJ_NOEVENT;
}

void MiniMap::Late_Update()
{
}

void MiniMap::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}

void MiniMap::Release()
{
}

void MiniMap::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"MiniMap", tex, 1925, 117, 58, 58);
}
