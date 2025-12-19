#pragma once
#include "SpriteObject.h"

class RightHand : public SpriteObject
{
	using Super = SpriteObject;
public:
	RightHand();
	~RightHand();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

	void CreateBullet(Vector dir, float angle);
	void CreateBullet2(Vector dir);

	void SetHands(Hands hand) { _chooseHand = hand; }
	Hands GetHand() { return _chooseHand; }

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

