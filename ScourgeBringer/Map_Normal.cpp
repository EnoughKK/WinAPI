#include "pch.h"
#include "Map_Normal.h"

Map_Normal::Map_Normal()
{
}

Map_Normal::Map_Normal(int type) : _type(type)
{
}

Map_Normal::~Map_Normal()
{
}

void Map_Normal::Init()
{
	_info._size = { 20.f, 20.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._hp = 1.f;

	CreateSprite();

	switch (_type)
	{
	case 1:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MapNormal_1");
		break;
	case 2:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MapNormal_2");
		break;
	case 3:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MapNormal_3");
		break;
	case 4:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MapNormal_4");
		break;
	case 5:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MapNormal_5");
		break;
	case 6:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MapNormal_6");
		break;
	case 7:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MapNormal_7");
		break;
	case 8:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MapNormal_8");
		break;
	case 9:
		_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"MapNormal_9");
		break;

	}

	
}

int Map_Normal::Update()
{
	if (_info._hp <= 0)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Map_Normal::Late_Update()
{
}

void Map_Normal::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                     
}

void Map_Normal::Release()
{
}

void Map_Normal::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"MapNormal_1", tex, 1944, 110, 7, 7);// 기본
	GET_SINGLE(ResourceManager)->CreateSprite(L"MapNormal_2", tex, 1936, 110, 7, 7);// 방문
	GET_SINGLE(ResourceManager)->CreateSprite(L"MapNormal_3", tex, 1928, 110, 7, 7);// 현위치
	GET_SINGLE(ResourceManager)->CreateSprite(L"MapNormal_4", tex, 1880, 118, 7, 7);// 상점
	GET_SINGLE(ResourceManager)->CreateSprite(L"MapNormal_5", tex, 1888, 118, 7, 7);// 상점방문
	GET_SINGLE(ResourceManager)->CreateSprite(L"MapNormal_6", tex, 1880, 110, 7, 7);// 보스
	GET_SINGLE(ResourceManager)->CreateSprite(L"MapNormal_7", tex, 1888, 110, 7, 7);// 보스방문
	GET_SINGLE(ResourceManager)->CreateSprite(L"MapNormal_8", tex, 1920, 102, 7, 7);// 물음표
	GET_SINGLE(ResourceManager)->CreateSprite(L"MapNormal_9", tex, 1904, 110, 7, 7);// 중앙
}
