#pragma once
#include "Scene.h"
#include "TilemapObject.h"

class LobbyScene : public Scene
{
	using Super = Scene;
public:
	LobbyScene();
	virtual ~LobbyScene();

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
	void SetTile();

	void GoDungeon();
private:
	TilemapObject* _tilemapObject = nullptr;

	float _goTime = 0.f;
};

