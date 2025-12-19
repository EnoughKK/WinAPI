#pragma once
#include "Object.h"

class Sprite;

class SpriteObject : public Object
{
	using Super = Object;
public:
	SpriteObject();
	virtual ~SpriteObject();

public:
	virtual void Init() abstract;
	virtual int  Update() abstract;
	virtual void Late_Update() abstract;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

	void UiRender(ID2D1HwndRenderTarget* _renderTarget);
	void SetSprite(Sprite* sprite) { _sprite = sprite; }

protected:
	Sprite* _sprite;
};

