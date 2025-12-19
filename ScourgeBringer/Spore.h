#pragma once
#include "FlipbookObject.h"
class Spore : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Spore();
	~Spore();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	void Move();
	void Attack();
private:
	void SetFlipbook();
	void IdleFlipbook();
	void MoveFlipbook();
	void AttackFlipbook();

	void TileCollision();
private:
	float	_sumTime = 0.f;
	bool _attackStart = false;
	float _attackDelay = 0.f;
};

