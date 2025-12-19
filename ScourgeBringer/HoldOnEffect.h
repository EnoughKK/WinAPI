#pragma once
#include "FlipbookObject.h"
class HoldOnEffect : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	HoldOnEffect();
	~HoldOnEffect();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

};

