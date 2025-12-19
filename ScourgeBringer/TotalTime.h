#pragma once
#include "Object.h"
#include <dwrite.h>

class TotalTime :
    public Object
{
public:
	TotalTime();
	~TotalTime();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	IDWriteFactory* _writeFactory = nullptr;
	IDWriteTextFormat* _textFormat = nullptr;
};

