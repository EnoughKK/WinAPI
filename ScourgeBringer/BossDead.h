#pragma once
#include "FlipbookObject.h"
class BossDead : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	BossDead();
	~BossDead();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime = 0.f;
};

