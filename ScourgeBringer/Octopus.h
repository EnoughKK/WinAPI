#pragma once
#include "FlipbookObject.h"
class Octopus : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Octopus();
	~Octopus();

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

	void SetFlipbook();
	void IdleFlipbook();
	void AttackFlipbook();
	void StunFlipbook();

	void TileCollision();

private:
	float	_sumTime = 0.f;
	float	_attackTime = 0.f;
	bool	_attackStart = false;
	float	_attackDelay = 0.f;
	bool	_motionPlay = false;
	int		_attackCnt = 0;
	Vector	_dest = {};
	float	_attckAngle = 0.f;

	float _smashSpeed = 600.f;
	bool _isStun = false;
	float _stunDelay = 0.f;
};

