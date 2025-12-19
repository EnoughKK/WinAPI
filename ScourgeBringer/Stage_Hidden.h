#pragma once
#include "Scene.h"
class Stage_Hidden : public Scene
{
	using Super = Scene;
public:
	Stage_Hidden();
	virtual ~Stage_Hidden();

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
	float _waveTime = 0.f;
	float _spawnDelay = 0.f;

	bool _sumon1 = false;
	bool _sumon2 = false;
	bool _sumon3 = false;
	bool _sumon4 = false;
	bool _sumon5 = false;
};

