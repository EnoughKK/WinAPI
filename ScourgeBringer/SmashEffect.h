#pragma once
#include "FlipbookObject.h"
class SmashEffect : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	SmashEffect();
	~SmashEffect();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime = 0.f;
};

