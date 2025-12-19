#pragma once
#include "Scene.h"
#include "TilemapObject.h"
#include <dwrite.h>

class StoreScene : public Scene
{
	using Super = Scene;
public:
	StoreScene();
	virtual ~StoreScene();

public:
	virtual void Init() override;
	virtual void Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release() override;

	TilemapObject* GetTileObj() { return _tilemapObject; }

private:
	void Load_Resource();
	void CreateSprite();
	void SetBackground();
	void SetTile();
	void InitUi();
	void UpdateUi();
	void Key_Input();

	void SetMiniMap();

private:
	IDWriteFactory* _writeFactory = nullptr;
	IDWriteTextFormat* _textFormat = nullptr;

	TilemapObject* _tilemapObject = nullptr;

	bool _isESC = false;
	Object* _menuBack = nullptr;
	Object* _goStartMenuButton = nullptr;

	// Ui
	Object* _bloodNumber1 = nullptr;
	Object* _bloodNumber2 = nullptr;
	Object* _bloodNumber3 = nullptr;

	Object* _bullet1_ui = nullptr;
	Object* _bullet2_ui = nullptr;
	Object* _bullet3_ui = nullptr;
	Object* _bullet4_ui = nullptr;
	Object* _bullet5_ui = nullptr;
	Object* _bullet6_ui = nullptr;

};

