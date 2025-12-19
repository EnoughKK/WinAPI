#pragma once
#include "FlipbookObject.h"
class Fly : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Fly();
	~Fly();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	void SetFlipbook();
	void IdleFlipbook();

	void TileCollision();

};

