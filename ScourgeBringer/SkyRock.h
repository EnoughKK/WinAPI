#pragma once
#include "SpriteObject.h"
class SkyRock : public SpriteObject
{
	using Super = SpriteObject;
public:
	SkyRock();
	virtual ~SkyRock();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
};

