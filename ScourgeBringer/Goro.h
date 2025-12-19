#pragma once
#include "FlipbookObject.h"
#include "TextBallon.h"

class Goro :
    public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Goro();
	~Goro();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	TextBallon* _textBallon = nullptr;
	bool _isOpen = false;
	float _sumTime = 0.f;
	float _prevTime = 0.f;
	int _cnt = 0;


};

