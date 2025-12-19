#include "pch.h"
#include "Door_Mark.h"

Door_Mark::Door_Mark()
{
}

Door_Mark::~Door_Mark()
{
}

void Door_Mark::Init()
{
	_info._size = { 40.f,120.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._hp = 1.f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"door_Mark");
}

int Door_Mark::Update()
{
	if (_info._hp <= 0)
	{
		return OBJ_DEAD;
	}

	return OBJ_NOEVENT;
}

void Door_Mark::Late_Update()
{
}

void Door_Mark::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Door_Mark::Release()
{
}

void Door_Mark::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Door_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"door_Mark", tex, 96, 192, 16, 16);
}
