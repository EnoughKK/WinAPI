#pragma once
#include "FlipbookObject.h"
class Special_Line :
    public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Special_Line();
	~Special_Line();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime = 0.f;

	float _finalAngle = 0.f;
	int _dir = 0.f;
};

