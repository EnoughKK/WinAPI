#pragma once
#include "FlipbookObject.h"
class RightHandEffect : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	RightHandEffect();
	~RightHandEffect();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

public:
	void SetHand(Hands hand) { _chooseHand = hand; }

private:
	void StandFlipbook();
	void UpFlipbook();
	void SideFlipbook();
	void AttackFlipbook();
	void ReadyFlipbook();

private:
	float _sumTime = 0.f;
	Hands _chooseHand = Hands::Stand;
};

