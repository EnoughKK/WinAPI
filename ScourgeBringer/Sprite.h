#pragma once
#include "ResourceBase.h"
#include "Texture.h"

class Sprite : public ResourceBase
{
public:
	Sprite(Texture* texture, float x, float y, float cutx, float cuty);
	virtual ~Sprite();

public:
	Vector	GetPos() { return Vector{ _x, _y }; }
	Vector	GetCutSize() { return Vector{ _cutCX, _cutCY }; }
	ID2D1Bitmap* GetBitmap() { return _texture->GetBitmap(); }

	Texture* GetTexture() { return _texture; }
private:
	Texture* _texture = nullptr;
	float _x;		// 자르기 기준 좌표
	float _y;
	float _cutCX;	// 잘리는 사이즈
	float _cutCY;

};

