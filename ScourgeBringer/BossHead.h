#pragma once
#include "SpriteObject.h"
class BossHead : public SpriteObject
{
	using Super = SpriteObject;
public:
	BossHead();
	~BossHead();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

	void SetHead(Heads head) { _chooseHead = head; }
	Heads GetHead() { return _chooseHead; }

private:
	void CreateSprite();

private:
	Heads _chooseHead = Heads::Stand;
	bool _startSumon = true;
	float _SumonTime = 0.f;
	bool _isSumon = false;
};

