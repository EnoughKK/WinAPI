#pragma once
#include "FlipbookObject.h"
#include "FlipBook.h"

class Item_Egg : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Item_Egg();
	~Item_Egg();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
};

