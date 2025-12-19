#pragma once
#include "Scene.h"
class DevScene : public Scene
{
public:
	DevScene();
	virtual ~DevScene();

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

