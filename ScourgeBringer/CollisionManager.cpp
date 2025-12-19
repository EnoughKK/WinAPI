#include "pch.h"
#include "CollisionManager.h"
#include "Player.h"

bool CollisionManager::OnlyCheck(Object* _Dst, Object* _Src)
{
	float		fWidth = fabsf(_Dst->GetPos().x - _Src->GetPos().x);
	float		fHeight = fabsf(_Dst->GetPos().y - _Src->GetPos().y);

	float		fRadiusX = (_Dst->GetSize().cx + _Src->GetSize().cx) * 0.5f;
	float		fRadiusY = (_Dst->GetSize().cy + _Src->GetSize().cy) * 0.5f;

	if (fRadiusX >= fWidth && fRadiusY >= fHeight)
		return true;

	return false;
}

bool CollisionManager::CheckRect(Object* _Dst, Object* _Src, float* pX, float* pY)
{
	float		fWidth = fabsf(_Dst->GetPos().x - _Src->GetPos().x);
	float		fHeight = fabsf(_Dst->GetPos().y - _Src->GetPos().y);

	float		fRadiusX = (_Dst->GetSize().cx + _Src->GetSize().cx) * 0.5f;
	float		fRadiusY = (_Dst->GetSize().cy + _Src->GetSize().cy) * 0.5f;

	if (fRadiusX >= fWidth && fRadiusY >= fHeight)
	{
		*pX = fRadiusX - fWidth;
		*pY = fRadiusY - fHeight;

		return true;
	}

	return false;
}

void CollisionManager::Collision_Rect(Object* Dst, Object* Src)
{
	float	fWidth(0.f), fHeight(0.f);

	if (CheckRect(Dst, Src, &fWidth, &fHeight))
	{
		// 상 하 충돌
		if (fWidth > fHeight)
		{
			// 상 충돌
			if (Dst->GetPos().y < Src->GetPos().y)
			{
				//Dst->Set_PosY(-fHeight);
				Dst->SetPos(Dst->GetPos().x, (Dst->GetPos().y - fHeight));
			}
			// 하 충돌
			else
			{
				//Dst->Set_PosY(fHeight);
				Dst->SetPos(Dst->GetPos().x, (Dst->GetPos().y + fHeight));
			}
		}

		// 좌 우 충돌
		else
		{
			// 좌 충돌
			if (Dst->GetPos().x < Src->GetPos().x)
			{
				Dst->SetPos(Dst->GetPos().x - fWidth, (Dst->GetPos().y));
			}
			// 우 충돌
			else
			{
				//Dst->Set_PosX(fWidth);
				Dst->SetPos(Dst->GetPos().x + fWidth, (Dst->GetPos().y));

			}
		}
	}
}

bool CollisionManager::CheckTile(Object* _Dst, Vector tilePos, OBJ_SIZE tileSize, float* pX, float* pY)
{
	Vector pos = _Dst->GetPos();
	float		fWidth = fabsf(_Dst->GetPos().x - tilePos.x);
	float		fHeight = fabsf(_Dst->GetPos().y - tilePos.y);

	float		fRadiusX = (_Dst->GetSize().cx + tileSize.cx) * 0.5f;
	float		fRadiusY = (_Dst->GetSize().cy + tileSize.cy) * 0.5f;

	if (fRadiusX >= fWidth && fRadiusY >= fHeight)
	{
		*pX = fRadiusX - fWidth;
		*pY = fRadiusY - fHeight;

		return true;
	}

	return false;
}

bool CollisionManager::Collision_Tile_Up(Object* Dst, Vector tilePos, OBJ_SIZE tileSize)
{
	float	fWidth(0.f), fHeight(0.f);

	if (CheckTile(Dst, tilePos, tileSize, &fWidth, &fHeight))
	{
		if (fWidth > fHeight)
		{
			// 상 충돌
			if (Dst->GetPos().y < tilePos.y)
			{
				Dst->SetPos(Dst->GetPos().x, (Dst->GetPos().y - fHeight));
				return true;
			}
		}
	}
	return false;
}

bool CollisionManager::Collision_Tile_Down(Object* Dst, Vector tilePos, OBJ_SIZE tileSize)
{
	float	fWidth(0.f), fHeight(0.f);

	if (CheckTile(Dst, tilePos, tileSize, &fWidth, &fHeight))
	{
		// 하 충돌
		if (fWidth > fHeight)
		{
			if (Dst->GetPos().y > tilePos.y)
			{
				Dst->SetPos(Dst->GetPos().x, (Dst->GetPos().y + fHeight));

				return true;
			}
		}
	}

	return false;
}

bool CollisionManager::Collision_Tile_Left(Object* Dst, Vector tilePos, OBJ_SIZE tileSize)
{
	float	fWidth(0.f), fHeight(0.f);

	if (CheckTile(Dst, tilePos, tileSize, &fWidth, &fHeight))
	{
		if (fWidth <= fHeight)
		{
			// 좌 충돌
			if (Dst->GetPos().x < tilePos.x)
			{
				Dst->SetPos(Dst->GetPos().x - fWidth, (Dst->GetPos().y));

				return true;
			}
		}
	}
	return false;
}

bool CollisionManager::Collision_Tile_Right(Object* Dst, Vector tilePos, OBJ_SIZE tileSize)
{
	float	fWidth(0.f), fHeight(0.f);

	if (CheckTile(Dst, tilePos, tileSize, &fWidth, &fHeight))
	{
		// 우 충돌
		if (fWidth <= fHeight)
		{
			if (Dst->GetPos().x > tilePos.x)
			{
				Dst->SetPos(Dst->GetPos().x + fWidth, (Dst->GetPos().y));
				
				return true;
			}
		}
	}

	return false;
}

bool CollisionManager::CollisionLine(Object* Dst, Vector tilePos, OBJ_SIZE tileSize, bool downJump)
{
	float tileTop = tilePos.y - tileSize.cy * 0.5f;
	
	float objBottom = Dst->GetPos().y + Dst->GetSize().cy * 0.5f;

	float tileLeft = tilePos.x - tileSize.cx * 0.5f;
	float tileRight = tilePos.x + tileSize.cx * 0.5f;

	float objLeft = Dst->GetPos().x - Dst->GetSize().cx * 0.5f;
	float objRight = Dst->GetPos().x + Dst->GetSize().cx * 0.5f;

	if (objRight < tileLeft || objLeft > tileRight)
		return false;

	float prevBottom = Dst->GetPrevPos().y + Dst->GetSize().cy * 0.5f;
	float currBottom = Dst->GetPos().y + Dst->GetSize().cy * 0.5f;

	if (prevBottom <= tileTop && currBottom >= tileTop)
	{
		if (downJump)
			return false;

		float newY = tileTop - Dst->GetSize().cy * 0.5f;
		Dst->SetPos(Dst->GetPos().x, newY);

		return true;
	}

	return false;
}