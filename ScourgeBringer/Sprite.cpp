#include "pch.h"
#include "Sprite.h"

Sprite::Sprite(Texture* texture, float x, float y, float cutx, float cuty)
	: _texture(texture), _x(x), _y(y), _cutCX(cutx), _cutCY(cuty)
{
}

Sprite::~Sprite()
{
}
