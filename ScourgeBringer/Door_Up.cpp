#include "pch.h"
#include "Door_Up.h"

Door_Up::Door_Up()
{
}

Door_Up::~Door_Up()
{
}

void Door_Up::Init()
{
	_info._size = { 120.f,120.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._hp = 1.f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Door_Up");
}

int Door_Up::Update()
{
	DoorCollision();

	return OBJ_NOEVENT;
}

void Door_Up::Late_Update()
{
}

void Door_Up::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Door_Up::Release()
{
}

void Door_Up::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Door_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Door_Up", tex, 864, 208, 48, 48);
}

void Door_Up::DoorCollision()
{
	const vector<Object*>* monsterList = GET_SINGLE(ObjectManager)->GetObjectList(MONSTER);
	const vector<Object*>* bulletList = GET_SINGLE(ObjectManager)->GetObjectList(MONSTER_PROJECTILE);
	const vector<Object*>* pbulletList = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER_PROJECTILE);
	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

	for (auto obj : (*monsterList))
	{
		if (_info._angle == 0.f || _info._angle == 180.f)
		{
			GET_SINGLE(CollisionManager)->Collision_Tile_Up(obj, _info._pos, _info._size);
			GET_SINGLE(CollisionManager)->Collision_Tile_Left(obj, _info._pos, _info._size);
			GET_SINGLE(CollisionManager)->Collision_Tile_Right(obj, _info._pos, _info._size);
			GET_SINGLE(CollisionManager)->Collision_Tile_Down(obj, _info._pos, _info._size);
		}
		else
		{
			GET_SINGLE(CollisionManager)->Collision_Tile_Up(obj, _info._pos, { _info._size.cy, _info._size.cx });
			GET_SINGLE(CollisionManager)->Collision_Tile_Left(obj, _info._pos, { _info._size.cy, _info._size.cx });
			GET_SINGLE(CollisionManager)->Collision_Tile_Right(obj, _info._pos, { _info._size.cy, _info._size.cx });
			GET_SINGLE(CollisionManager)->Collision_Tile_Down(obj, _info._pos, { _info._size.cy, _info._size.cx });
		}
	}

	for (auto obj : (*bulletList))
	{
		if (_info._angle == 0.f || _info._angle == 180.f)
		{
			if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(obj, _info._pos, _info._size)
				|| GET_SINGLE(CollisionManager)->Collision_Tile_Left(obj, _info._pos, _info._size)
				|| GET_SINGLE(CollisionManager)->Collision_Tile_Right(obj, _info._pos, _info._size)
				|| GET_SINGLE(CollisionManager)->Collision_Tile_Down(obj, _info._pos, _info._size))
			{
				obj->SetHp(0);
			}
		}
		else
		{
			if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(obj, _info._pos, { _info._size.cy, _info._size.cx })
				|| GET_SINGLE(CollisionManager)->Collision_Tile_Left(obj, _info._pos, { _info._size.cy, _info._size.cx })
				|| GET_SINGLE(CollisionManager)->Collision_Tile_Right(obj, _info._pos, { _info._size.cy, _info._size.cx })
				|| GET_SINGLE(CollisionManager)->Collision_Tile_Down(obj, _info._pos, { _info._size.cy, _info._size.cx }))
			{
				obj->SetHp(0);
			}
		}
	}
}
