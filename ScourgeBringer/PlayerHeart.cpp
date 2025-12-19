#include "pch.h"
#include "PlayerHeart.h"

PlayerHeart::PlayerHeart()
{
}

PlayerHeart::~PlayerHeart()
{
}

void PlayerHeart::Init()
{
	_info._pos = { 40.f, 35.f };
	_info._size = { 30.f, 30.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerHeart_Ui");
}

int PlayerHeart::Update()
{
	return OBJ_NOEVENT;
}

void PlayerHeart::Late_Update()
{
}

void PlayerHeart::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}

void PlayerHeart::Release()
{
}

void PlayerHeart::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerHeart_Ui", tex, 1830, 153, 12, 12);
}
