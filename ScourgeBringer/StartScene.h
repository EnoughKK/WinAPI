#pragma once
#include "Scene.h"
class StartScene : public Scene
{
	using Super = Scene;
public:
	StartScene();
	virtual ~StartScene();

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
};

