#pragma once
#include "FlipbookObject.h"
class DashAttack : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	DashAttack();
	~DashAttack();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	void Collision();

	float _sumTime;
};

