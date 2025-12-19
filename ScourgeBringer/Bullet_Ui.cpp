#include "pch.h"
#include "Bullet_Ui.h"

Bullet_Ui::Bullet_Ui()
{
}

Bullet_Ui::~Bullet_Ui()
{
}

void Bullet_Ui::Init()
{
	_info._pos = { 45.f, WINCY/2 - 10.f};
	_info._size = { 20.f, 50.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_isUsed = false;

	CreateSprite();
}

int Bullet_Ui::Update()
{
	if(_isUsed)
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet_Ui2");
	else
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Bullet_Ui1");

	return OBJ_NOEVENT;
}

void Bullet_Ui::Late_Update()
{
}

void Bullet_Ui::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}

void Bullet_Ui::Release()
{
}

void Bullet_Ui::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet_Ui1", tex, 1669, 637, 8, 21);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Bullet_Ui2", tex, 1637, 637, 8, 21);
}
