#pragma once
#include "FlipbookObject.h"
class Shotgun_Bullet : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Shotgun_Bullet();
	~Shotgun_Bullet();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
private:
	void Collider();

	float _sumTime = 0.f;
	Object* _shotGunDead = nullptr;
};

