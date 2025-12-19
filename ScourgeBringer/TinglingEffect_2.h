#pragma once
#include "FlipbookObject.h"
class TinglingEffect_2 : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	TinglingEffect_2();
	~TinglingEffect_2();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime = 0.f;
};

