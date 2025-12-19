#pragma once
#include "FlipbookObject.h"
#include "FlipBook.h"
#include "Special_Energy.h"

enum class PlayerState
{
	idle,
	run,
	JumpUp,
	JumpDown,
	DoubleJump,
	Lean,
	DashAtk,

	End
};

class Player : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Player();
	~Player();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	void SetFlipbook();
	void IdleFlipbook();
	void RunFlipbook();
	void JumpUpFlipbook();
	void JumpDownFlipbook();
	void DoubleJumpFlipbook();
	void SwordAttackFlipbook();
	void JumpSwordAttackFlipbook();
	void RunSwordAttackFlipbook();
	void SmashFlipbook();
	void SmashFlipbook2();
	void SlideFlipbook();

	void Key_Input();
	void ChooseFlipbook();
	void TileCollsion();
	void MonsterCollision();
	void EffectUpdate();
public:
	float GetJumpSpeed() { return _jumpSpeed; }
	void SetJumpSpeed(float speed) { _jumpSpeed = speed; }
	
	bool& GetUnHit() { return _unHit; }

	void InitJump();

	int& GetPowerUp() { return _powerUp; }

	int& GetBulletCnt() { return _bulletCnt; }

	void SetDownJump(bool set) { _isDownJump = set; }
	bool GetDownJump() { return _isDownJump; }

	void SetPetPos(Vector pos) { _pet->SetPos(pos.x, pos.y); }

	void SetSlide(bool isSlide) { _isSlide = isSlide; }
	void SetWallDir(bool isRight) { _isRightWall = isRight; }

	void Sumon();
	void SetPury(bool canPury) { _canPury = canPury; }

	void GetSpecial();

	void SetHidden(bool isHidden) { _isHidden = isHidden; }

private:
	Object* _pet = nullptr;
	int _bulletCnt;

	PlayerState _state;
	int _powerUp = 0;

	float _runSumTime;
	float _jumpSumTime;

	float _jumpSpeed;
	int _jumpCnt;

	bool _isSwordAttack = false;
	float _swordAttackDelay = 0.f;
	Vector _swordAttackDir = {};

	bool _isDash = false;
	float _dashSpeed = 20.f;
	float _dashDelay = 0.f;
	float _dashTime = 0.13f;		// 대시 공격 시간
	Vector _dashDir = {};			// 대시 공격 방향
	
	bool _isSmash = false;
	float _smashDelay = 0.f;
	bool _isSmashEffect = false;

	bool _unHit = false;
	float _unHitDelay = 0.f;
	float _unHitEffectDelay = 0.f;

	bool _isDownJump = false;
	float _DownJumpColDelay = 0.f;

	bool _isSlide = false;
	bool _slideStart = true;
	bool _isSlideRun = false;
	float _slideSpeed = 0.f;
	float _slideTime = 0.f;
	bool _isRightWall = true;

	bool _endSlide = false;
	float _slideADTime = 0.f;

	bool _hitEffect = false;

	bool _isSumon = false;
	float _sumonDelay = 0.f;

	bool _canPury = true;

	int _attackCnt = 0;
	int _dashCnt = 0;
	int _smashCnt = 0;

	bool _SpecialAtk = false;
	bool _targetEffect = false;
	float _specialTime = 0.f;
	float _specialDelay = 0.f;
	bool _canSpecial = true;

	Object* _SE = nullptr;
	float _getSPTime = 0.f;

	bool _isHidden;
};

