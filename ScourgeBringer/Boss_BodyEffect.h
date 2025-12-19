#pragma once
#include "FlipbookObject.h"
class Boss_BodyEffect : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Boss_BodyEffect();
	~Boss_BodyEffect();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime;
};

