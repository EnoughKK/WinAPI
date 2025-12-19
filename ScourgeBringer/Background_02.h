#pragma once
#include "SpriteObject.h"
class Background_02 : public SpriteObject
{
	using Super = SpriteObject;
public:
	Background_02();
	virtual ~Background_02();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
};

