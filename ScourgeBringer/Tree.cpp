#include "pch.h"
#include "Tree.h"

Tree::Tree()
{
}

Tree::~Tree()
{
}

void Tree::Init()
{
	_info._pos = { WINCX / 2 , WINCY / 2 };
	_info._size = { 1000.f, 560.f };
	_info._flipX = false;

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Tree");
}

int Tree::Update()
{
	return OBJ_NOEVENT;
}

void Tree::Late_Update()
{

}

void Tree::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
