#pragma once
#include "SpriteObject.h"

class Pet : public SpriteObject
{
	using Super = SpriteObject;
public:
	Pet();
	~Pet();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

	void SetGunType(GunType type) { _gunType = type; }

private:
	void CreateSprite();

	void Rifle();
	void ShotGun();

private:
	GunType _gunType = GunType::Rifle;
};

