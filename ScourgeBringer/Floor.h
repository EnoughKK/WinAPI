#pragma once
#include "Object.h"
class Floor : public Object
{
public:
	Floor();
	~Floor();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

	void DoorCollision();
	
};

