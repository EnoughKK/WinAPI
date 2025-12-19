#pragma once
#include "FlipbookObject.h"
class Boss_HitEffect : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Boss_HitEffect();
	~Boss_HitEffect();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	void Effect1();
	void Effect2();
private:
	float _sumTime;
};

