#pragma once
#include "FlipbookObject.h"
class Item_ShotGun : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Item_ShotGun();
	~Item_ShotGun();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _delay = 0.f;
};

