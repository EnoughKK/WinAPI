#pragma once
#include "Scene.h"
#include "TilemapObject.h"

class EditorScene : public Scene
{
public:
	EditorScene();
	virtual ~EditorScene();

public:
	virtual void Init() override;
	virtual void Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release() override;

private:
	void Load_Resource();
	void CreateSprite();
	void SetBackground();

	void Key_Input();

private:
	TilemapObject* _tilemapObject = nullptr;
	TilemapObject* _pickTileObject = nullptr;
	bool _pickTile = false;

	bool _isESC = false;
	Object* _menuBack = nullptr;
	Object* _goStartMenuButton = nullptr;
};

