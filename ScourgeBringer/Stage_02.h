#pragma once
#include "Scene.h"
#include "TilemapObject.h"

class Stage_02 :
    public Scene
{
	using Super = Scene;
public:
	Stage_02();
	virtual ~Stage_02();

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

	void Wave1();
	void Wave2();

private:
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

	bool _wave1 = false;
	bool _wave2 = false;
	float _sumTime = 0.f;
};

