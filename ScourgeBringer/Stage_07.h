#pragma once
#include "Scene.h"
class Stage_07 : public Scene
{
	using Super = Scene;
public:
	Stage_07();
	virtual ~Stage_07();

public:
	virtual void Init() override;
	virtual void Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release() override;

	void Wave1();
	void Wave2();

private:
	void SetTile();
	void SetMiniMap();

private:
	bool _wave1 = false;
	bool _wave2 = false;
	float _sumTime = 0.f;
};

