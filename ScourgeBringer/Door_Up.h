#pragma once
#include "SpriteObject.h"
class Door_Up : public SpriteObject
{
	using Super = SpriteObject;
public:
	Door_Up();
	~Door_Up();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	void CreateSprite();
	void DoorCollision();
};

