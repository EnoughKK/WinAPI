#pragma once
#include "SpriteObject.h"
class Map_Middle : public SpriteObject
{
	using Super = SpriteObject;
public:
	Map_Middle();
	~Map_Middle();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	void CreateSprite();
};

