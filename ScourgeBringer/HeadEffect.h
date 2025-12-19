#pragma once
#include "FlipbookObject.h"
class HeadEffect :public FlipbookObject
{
	using Super = FlipbookObject;
public:
	HeadEffect();
	~HeadEffect();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

	void SetHead(Heads head) { _chooseHead = head; }

private:
	void StandFlipbook();
	void LeftFlipbook();
	void RightFlipbook();
	void GroggyFlipbook();

private:
	float _sumTime = 0.f;
	Heads _chooseHead = Heads::Stand;
};

