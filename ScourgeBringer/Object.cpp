#include "pch.h"
#include "Object.h"
#include "Monster_Blood.h"

Object::Object()
{
	ZeroMemory(&_info, 0, sizeof(_info));
}

Object::~Object()
{
}

void Object::MonsterHitEffect(Vector playerPos)
{
	POINT TempMousePos = GET_SINGLE(InputManager)->GetMousePos();
	Vector MousePos = { (float)TempMousePos.x, (float)TempMousePos.y };

	Vector effectDir = { MousePos.x - playerPos.x, MousePos.y - playerPos.y };
	effectDir.Normalize();
	float effectAngle = atan2(effectDir.y, effectDir.x) * 180.f / PI;

	Object* monster_Blood = new Monster_Blood;
	monster_Blood->SetAngle(effectAngle);
	monster_Blood->Init();
	monster_Blood->SetPos(_info._pos.x + effectDir.x * 30, _info._pos.y + effectDir.y * 30);
	GET_SINGLE(ObjectManager)->Add(HIT_EFFECT, monster_Blood);
}

void Object::Update_Rect()
{
	_Rect.left = LONG(_info._pos.x - (_info._size.cx / 2.f));
	_Rect.top = LONG(_info._pos.y - (_info._size.cy / 2.f));
	_Rect.right = LONG(_info._pos.x + (_info._size.cx / 2.f));
	_Rect.bottom = LONG(_info._pos.y + (_info._size.cy / 2.f));
}
