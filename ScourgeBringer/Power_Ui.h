#pragma once
#include "SpriteObject.h"
#include <dwrite.h>

class Power_Ui : public SpriteObject
{
	using Super = SpriteObject;
public:
	Power_Ui();
	~Power_Ui();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	void CreateSprite();

private:
	IDWriteFactory* _writeFactory = nullptr;
	IDWriteTextFormat* _textFormat = nullptr;
};

