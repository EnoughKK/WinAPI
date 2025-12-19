#pragma once
#include "Object.h"
#include "FlipBook.h"

class FlipbookObject : public Object
{
	using Super = Object;
public:
	FlipbookObject();
	virtual ~FlipbookObject();

public:
	virtual void Init() abstract;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget);
	void SetFlipbook(FlipBook* fb);
	void Reset();

protected:
	virtual void Flipbook_Update();

protected:
	FlipBook* _flipbook = nullptr;
	float _sumTime;
	int32 _idx = 0;
};

