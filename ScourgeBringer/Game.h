#pragma once
#include <dwrite.h>

class Game
{
public:
	Game();
	~Game();

public:
	void Init();
	void Update();
	void Late_Update();
	void Render();
	void Release();

private:
	HWND _hwnd = {};

	ID2D1Factory* _factory = nullptr;
	ID2D1HwndRenderTarget* _renderTarget = nullptr;

	IDWriteFactory* _writeFactory = nullptr;
	IDWriteTextFormat* _textFormat = nullptr;

};

