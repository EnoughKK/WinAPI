#pragma once
#include "FlipbookObject.h"
class Blood_Fly : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Blood_Fly();
	~Blood_Fly();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
private:
	float _sumTime = 0.f;
	int _random_number = 0;

	bool _isCome = false;
};

