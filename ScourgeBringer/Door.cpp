#include "pch.h"
#include "Door.h"
#include "Door_Effect.h"

Door::Door()
{
}

Door::~Door()
{
	Object* doorEffect = new Door_Effect;
	doorEffect->SetPos(_info._pos.x, _info._pos.y);
	doorEffect->SetAngle(_info._angle);
	doorEffect->Init();
	GET_SINGLE(ObjectManager)->Add(EFFECT, doorEffect);
}

void Door::Init()
{
	_info._size = { 40.f,120.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_info._hp = 1.f;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"door");
}

int Door::Update()
{
	DoorCollision();

	if (_info._hp <= 0)
	{
		return OBJ_DEAD;
	}

	return OBJ_NOEVENT;
}

void Door::Late_Update()
{
}

void Door::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}

void Door::Release()
{
}

void Door::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Door_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"door", tex, 336, 48, 16, 48);
}

void Door::DoorCollision()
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
			GET_SINGLE(CollisionManager)->Collision_Tile_Up(obj, _info._pos, {_info._size.cy, _info._size.cx});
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

	for (auto obj : (*pbulletList))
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
	
	if (_info._angle == 0.f || _info._angle == 180.f)
	{
		GET_SINGLE(CollisionManager)->Collision_Tile_Up(player, _info._pos, _info._size);
		GET_SINGLE(CollisionManager)->Collision_Tile_Left(player, _info._pos, _info._size);
		GET_SINGLE(CollisionManager)->Collision_Tile_Right(player, _info._pos, _info._size);
		GET_SINGLE(CollisionManager)->Collision_Tile_Down(player, _info._pos, _info._size);
	}
	else
	{
		GET_SINGLE(CollisionManager)->Collision_Tile_Up(player, _info._pos, { _info._size.cy, _info._size.cx });
		GET_SINGLE(CollisionManager)->Collision_Tile_Left(player, _info._pos, { _info._size.cy, _info._size.cx });
		GET_SINGLE(CollisionManager)->Collision_Tile_Right(player, _info._pos, { _info._size.cy, _info._size.cx });
		GET_SINGLE(CollisionManager)->Collision_Tile_Down(player, _info._pos, { _info._size.cy, _info._size.cx });
	}
}
