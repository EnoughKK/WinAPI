#pragma once
#include "FlipbookObject.h"
class RHandSumon : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	RHandSumon();
	~RHandSumon();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	float _sumTime = 0.f;
	bool _startSumon = true;
	float _SumonTime = 0.f;
};

