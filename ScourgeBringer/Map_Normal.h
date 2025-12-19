#pragma once
#include "SpriteObject.h"
class Map_Normal : public SpriteObject
{
	using Super = SpriteObject;
public:
	Map_Normal();
	Map_Normal(int type);
	~Map_Normal();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	void CreateSprite();

	int _type = 0;
};

