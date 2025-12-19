#pragma once
#include "FlipbookObject.h"
class GetSP_Effect :
    public FlipbookObject
{
	using Super = FlipbookObject;
public:
	GetSP_Effect();
	~GetSP_Effect();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime = 0.f;
};

