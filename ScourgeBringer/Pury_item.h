#pragma once
#include "FlipbookObject.h"
class Pury_item : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Pury_item();
	~Pury_item();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
};

