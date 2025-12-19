#include "pch.h"
#include "BloodCoin.h"

BloodCoin::BloodCoin()
{
}

BloodCoin::~BloodCoin()
{
}

void BloodCoin::Init()
{
	_info._pos = { WINCX - 60, WINCY - 80.f };
	_info._size = { 30.f, 30.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._hp = 1;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"BloodCoin_Ui");
}

int BloodCoin::Update()
{
	if (_info._hp <= 0)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void BloodCoin::Late_Update()
{
}

void BloodCoin::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}

void BloodCoin::Release()
{
}

void BloodCoin::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"BloodCoin_Ui", tex, 1906, 132, 10, 10);
}
