#pragma once
#include "Object.h"
#include <dwrite.h>

class TextButton : public Object
{
public:
	TextButton();
	TextButton(const wstring text);
	TextButton(const wstring text, SceneType sceneType);
	~TextButton();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

	void SetSceneType(SceneType scenetype) { _sceneType = scenetype; }

private:
	IDWriteFactory* _writeFactory = nullptr;
	IDWriteTextFormat* _textFormat = nullptr;

	wstring _text = L"";
	D2D1::ColorF _color = D2D1::ColorF::White;
	SceneType _sceneType = SceneType::None;

	bool _isOnButton = false;
};

