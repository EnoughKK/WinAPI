#pragma once
#include "FlipbookObject.h"

class Player_Hit : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Player_Hit();
	~Player_Hit();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime = 0.f;
};

