#pragma once

class CollisionManager
{
	DECLARE_SINGLE(CollisionManager)

	bool OnlyCheck(Object* _Dst, Object* _Src);
	bool CheckRect(Object* _Dst, Object* _Src, float* pX, float* pY);
	void Collision_Rect(Object* Dst, Object* Src);
	bool CheckTile(Object* _Dst, Vector tilePos, OBJ_SIZE tileSize, float* pX, float* pY);

	bool Collision_Tile_Up(Object* Dst, Vector tilePos, OBJ_SIZE tileSize);
	bool Collision_Tile_Down(Object* Dst, Vector tilePos, OBJ_SIZE tileSize);
	bool Collision_Tile_Left(Object* Dst, Vector tilePos, OBJ_SIZE tileSize);
	bool Collision_Tile_Right(Object* Dst, Vector tilePos, OBJ_SIZE tileSize);

	bool CollisionLine(Object* Dst, Vector tilePos, OBJ_SIZE tileSize, bool downJump = false);

};

