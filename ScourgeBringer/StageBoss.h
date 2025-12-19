#pragma once
#include "Scene.h"
#include "TilemapObject.h"
#include <dwrite.h>

class StageBoss : public Scene
{
	using Super = Scene;
public:
	StageBoss();
	virtual ~StageBoss();

public:
	virtual void Init() override;
	virtual void Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release() override;

	TilemapObject* GetTileObj() { return _tilemapObject; }

private:
	void SetTile();
	void Key_Input();

	void HpAnim(ID2D1HwndRenderTarget* _renderTarget);

	void SetMiniMap();

private:
	IDWriteFactory* _writeFactory = nullptr;
	IDWriteTextFormat* _textFormat = nullptr;

	TilemapObject* _tilemapObject = nullptr;

	bool _isESC = false;
	Object* _menuBack = nullptr;
	Object* _goStartMenuButton = nullptr;

	float _animTime = 0.f;

	// Ui
	Object* _bloodNumber1 = nullptr;
	Object* _bloodNumber2 = nullptr;
	Object* _bloodNumber3 = nullptr;

	float _sumTime = 0.f;
	float _sumonPotal = 0.f;
	bool _isSumon = false;
};

