#pragma once
#include "FlipbookObject.h"
class ChimneyEffect : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	ChimneyEffect();
	~ChimneyEffect();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
};

