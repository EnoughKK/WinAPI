#pragma once
#include "FlipbookObject.h"
class Item_Power : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Item_Power();
	~Item_Power();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
};

