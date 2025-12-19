#pragma once
#include "FlipbookObject.h"
class Rifle_bullet : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Rifle_bullet();
	~Rifle_bullet();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
private:
	void Collider();
	float _sumTime = 0.f;
};

