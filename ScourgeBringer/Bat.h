#pragma once
#include "FlipbookObject.h"
class Bat : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Bat();
	~Bat();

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

private:
	void SetFlipbook();
	void IdleFlipbook();
	void AttackFlipbook();
	void StunFlipbook();

	void TileCollision();
	void AttackCollision();

	//void HitEffect(Vector player_pos);

private:
	Vector	_dest;
	Vector _startPos;
	float	_sumTime = 0.f;
	float	_attackTime = 0.f;
	bool	_attackStart = false;
	float	_attackDelay = 0.f;
	bool _motionPlay = false;
	float _attackSpeed = 6.0f;
	bool _playerCol = false;

	float _smashSpeed = 600.f;
	bool _isStun = false;
	float _stunDelay = 0.f;
};

