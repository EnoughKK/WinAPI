#pragma once
#include "Object.h"
class Potal : public Object
{
public:
	Potal();
	Potal(SceneType sceneType, ChangeLocation* pEndloc, ChangeLocation endLoc);
	~Potal();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

	void SetEffect(bool iseffect) { _isEffect = iseffect; }
	bool GetEffectStart() { return _effectStart; }

private:
	SceneType _sceneType = SceneType::None;
	ChangeLocation* _pEndloc;
	ChangeLocation _endLoc;

	bool _isEffect = false;
	bool _effectStart = false;
	float _effectTime = 0.f;
};

