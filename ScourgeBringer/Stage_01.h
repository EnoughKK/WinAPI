#pragma once
#include "Scene.h"
#include "TilemapObject.h"


class Stage_01 : public Scene
{
	using Super = Scene;
public:
	Stage_01();
	virtual ~Stage_01();

public:
	virtual void Init() override;
	virtual void Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release() override;

private:
	void SetTile();
	void SetMiniMap();
};

