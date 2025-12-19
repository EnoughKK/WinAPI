#pragma once
#include "Object.h"

class BlackOutEffect : public Object
{
public:
	BlackOutEffect();
	~BlackOutEffect();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime = 0.f;
};

