#pragma once
#include "FlipbookObject.h"
class IdleSwordAtk_1 : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	IdleSwordAtk_1();
	~IdleSwordAtk_1();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime;
};

