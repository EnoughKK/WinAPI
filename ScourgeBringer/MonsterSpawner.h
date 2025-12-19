#pragma once
#include "Object.h"
class MonsterSpawner : public Object
{
public:
	MonsterSpawner();
	MonsterSpawner(MT monsterType);
	~MonsterSpawner();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	float _sumTime = 0.f;
	MT _monsterType = MT::Bat;
};

