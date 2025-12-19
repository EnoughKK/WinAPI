#pragma once
#include "FlipbookObject.h"

class Bee : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Bee();
	~Bee();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	void Move();
	void Attack();
	void SmashHit();

	void TileCollision();
private:
	void SetFlipbook();
	void IdleFlipbook();
	void AttackFlipbook();

private:
	float _smashSpeed = 600.f;
	float	_attackTime = 0.f;
	Vector	_dest = {};

	float	_sumTime = 0.f;
	bool	_attackStart = false;
	float	_attackDelay = 0.f;
	bool	_motionPlay = false;
	int		_attackCnt = 0;
	float	_attckAngle = 0.f;
};