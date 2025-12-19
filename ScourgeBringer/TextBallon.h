#pragma once
#include "FlipbookObject.h"
#include "TextBallon.h"
#include <dwrite.h>

class TextBallon : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	TextBallon();
	~TextBallon();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

	void CreateFlipbook();
	void SetOpen(bool isOpen) { _isOpen = isOpen; }
private:
	void TextInit();

	bool _isOpen = true;
	bool _changeFb = true;
	bool _Goro = true;

	IDWriteFactory* _writeFactory = nullptr;
	IDWriteTextFormat* _textFormat = nullptr;
	wstring _text = L"";

	float _sumTime = 0.f;
	Object* _goroSprite = nullptr;

};

