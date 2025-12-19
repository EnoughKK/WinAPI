#pragma once
#include "SpriteObject.h"

class Hit_Orange : public SpriteObject
{
public:
	Hit_Orange();
	~Hit_Orange();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime = 0.f;
};

