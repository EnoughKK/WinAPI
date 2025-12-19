#pragma once
#include "SpriteObject.h"

enum class Location
{
	Mid,
	LT,
	RT,
	LB,
	RB,

	End
};

enum class BossPattern
{
	None,
	ToLT,
	ToRT,
	ToLB,
	ToRB,
	ToMid,
	Pattern1,
	Pattern2,
	Pattern3,
	Pattern4,
	Pattern5,
	SmashHit,

	End
};

typedef struct PointLocation
{
	Vector Mid = { WINCX / 2 , WINCY / 2 };
	Vector LeftTop = { 370, 300 };
	Vector RightTop = { WINCX - 370, 300 };
	Vector LeftBottom = { 250 , WINCY - 200 };
	Vector RightBottom = { WINCX - 250 , WINCY - 200 };
}PL;

class Boss : public SpriteObject
{
	using Super = SpriteObject;
public:
	Boss();
	~Boss();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

	void HitEffect(Vector player_pos);
	Object* GetHead() { return _Head; }
	Object* GetLeftHand() { return _leftHand; }
	Object* GetRightHand() { return _rightHand; }
	
private:
	void LoadResource();
	void CreateSprite();

	void PartsUpdate();
private:
	void ToRT();
	void ToLT();
	void ToLB();
	void ToRB();
	void ToMid();
	void Pattern1();
	void Pattern2();
	void Pattern3();
	void Pattern4();
	void Pattern5();
	void SmashHit();

private:
	void MoveHead();
	void MoveHand();
	void CreateBullet();
	void CreateBulletOnce();
	void CreateBullet1(float angle);
	void CreateBullet2(float angle);
	void CreateBullet2_R(float angle);
	void CreateBullet2_L(float angle);
	void Pattern4Bullet();
	void Pattern5Bullet();

	void DeadEffect();

private:
	Object* _Head = nullptr;
	Object* _leftHand = nullptr;
	Object* _rightHand = nullptr;
	Vector _headPos = { _info._pos.x, _info._pos.y - 70.f };
	Vector _leftHandPos = { _info._pos.x - 95.f, _info._pos.y + 35.f };
	Vector _rightHandPos = { _info._pos.x + 95.f, _info._pos.y + 35.f };

	float _partsSpeed = 1.0f;
	float _gSpeed = 0.f;
	float _headMoveTime = 0.f;
	bool _headDir = true;
	float _handMoveTime = 0.f;
	bool _handDir = true;

	Vector _dir;
	PointLocation _PL;

	// 보스 패턴
	int _patternCnt = 11;

	Location _loc;
	BossPattern _pattern;
	bool _canPattern;
	float _patternDelay;
	bool _createMark = false;

	float _dstLength = 0.f;
	float _handLength = 0.f;
	float _headLength = 0.f;
	float _handLengthx = 0.f;
	Vector _startPos = {};

	float _patternTime1 = 0.f;
	float _patternTime2 = 0.f;
	float _patternTime3 = 0.f;
	float _patternSpeed1 = 1.f;
	float _patternSpeed2 = 0.f;

	bool effect1 = true;
	bool effect2 = true;
	bool effect3 = true;
	bool effect4 = true;
	bool effect5 = true;
	bool effect6 = true;
	bool effect7 = true;
	bool effect8 = true;
	float _bulletDelay = 0.f;
	int _bulletCnt = 0;

	float _smashSpeed = 1400.f;
	bool _isStun = false;
	float _stunDelay = 0.f;
	Vector	_dest = {};

	bool _startSumon = true;
	float _SumonTime = 0.f;

	bool _isDead = false;
	float _DeadTime = 0.f;
	
	bool _soundPlay = false;
};

