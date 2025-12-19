#pragma once
#include "SpriteObject.h"
class Tree : public SpriteObject
{
	using Super = SpriteObject;
public:
	Tree();
	virtual ~Tree();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
};

