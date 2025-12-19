#include "pch.h"
#include "BloodNumber.h"

BloodNumber::BloodNumber()
{
}

BloodNumber::~BloodNumber()
{
}

void BloodNumber::Init()
{
	_info._pos = { WINCX - 90.f, WINCY - 81.f };
	_info._size = { 16.f, 32.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._blood = 10;
	_info._hp = 1;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"ZeroNumber_Ui");
}

int BloodNumber::Update()
{
	switch (_info._blood)
	{
	case 0:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number0_Ui");
		break;
	case 1:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number1_Ui");
		break;
	case 2:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number2_Ui");
		break;
	case 3:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number3_Ui");
		break;
	case 4:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number4_Ui");
		break;
	case 5:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number5_Ui");
		break;
	case 6:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number6_Ui");
		break;
	case 7:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number7_Ui");
		break;
	case 8:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number8_Ui");
		break;
	case 9:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Number9_Ui");
		break;
	default:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"ZeroNumber_Ui");
		break;
	}

	if (_info._hp <= 0)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void BloodNumber::Late_Update()
{
}

void BloodNumber::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::UiRender(_renderTarget);
}

void BloodNumber::Release()
{
}

void BloodNumber::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"ZeroNumber_Ui", tex, 1645, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number0_Ui", tex, 1651, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number1_Ui", tex, 1657, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number2_Ui", tex, 1663, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number3_Ui", tex, 1669, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number4_Ui", tex, 1675, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number5_Ui", tex, 1681, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number6_Ui", tex, 1687, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number7_Ui", tex, 1693, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number8_Ui", tex, 1699, 761, 5, 9);
	GET_SINGLE(ResourceManager)->CreateSprite(L"Number9_Ui", tex, 1705, 761, 5, 9);
}
