#pragma once
#include "SpriteObject.h"

class LeftHand : public SpriteObject
{
	using Super = SpriteObject;
public:
	LeftHand();
	~LeftHand();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

	void SetHands(Hands hand) { _chooseHand = hand; }
	Hands GetHand() { return _chooseHand; }

	void CreateBullet(Vector dir, float angle);
	void CreateBullet2(Vector dir);

private:
	void CreateSprite();

private:
	Hands _chooseHand = Hands::Stand;
	float _bulletDelay = 0.f;
	float _bulletDelay2 = 0.f;
	float _SumonTime = 0.f;
	bool _isSumon = false;
	bool _startSumon = true;
};

