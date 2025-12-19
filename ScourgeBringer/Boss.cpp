#include "pch.h"
#include "Boss.h"
#include "BossHead.h"
#include "LeftHand.h"
#include "RightHand.h"
#include "Boss_HitEffect.h"
#include "Boss_BodyEffect.h"
#include "HeadEffect.h"
#include "LeftHandEffect.h";
#include "RightHandEffect.h"
#include "MarkEffect.h"
#include "ElectroEffect_1.h"
#include "BigCrashEffect.h"
#include "TinglingEffect_1.h"
#include "TinglingEffect_2.h"
#include "BlackOutEffect.h"
#include "Bullet1.h"
#include "Bullet2.h"
#include "Player.h"
#include <random>
#include "TilemapObject.h"
#include "BossSumon.h"
#include "BossDead.h"
#include "Blood_Fly.h"

Boss::Boss()
{
}

Boss::~Boss()
{
}

void Boss::Init()
{
	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { 280.f,200.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 0.f;
	_headMoveTime = 0.f;
	_info._maxHp = 200;
	_info._hp = 200;
	_info._smashHit = false;

	LoadResource();
	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Boss_Body");

	{
		_Head = new BossHead;
		_Head->Init();
		_Head->SetPos(_info._pos.x, _info._pos.y - 70.f);
		GET_SINGLE(ObjectManager)->Add(BOSSBODY, _Head);
	}

	{
		_leftHand = new LeftHand;
		_leftHand->Init();
		_leftHand->SetPos(_info._pos.x - 95.f, _info._pos.y + 35.f);
		GET_SINGLE(ObjectManager)->Add(BOSSBODY, _leftHand);
	}

	{
		_rightHand = new RightHand;
		_rightHand->Init();
		_rightHand->SetPos(_info._pos.x + 95.f, _info._pos.y + 35.f);
		GET_SINGLE(ObjectManager)->Add(BOSSBODY, _rightHand);
	}

	_headPos = { _info._pos.x, _info._pos.y - 70.f };
	_leftHandPos = { _info._pos.x - 95.f, _info._pos.y + 35.f };
	_rightHandPos = { _info._pos.x + 95.f, _info._pos.y + 35.f };

	_loc = Location::Mid;
	_pattern = BossPattern::None;
	_canPattern = true;
	_patternDelay = 0.f;

	Object* sumon = new BossSumon;
	sumon->SetPos(WINCX/2, WINCY/2);
	sumon->Init();
	GET_SINGLE(ObjectManager)->Add(EFFECT, sumon);
}

int Boss::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	if (!_isDead)
	{
		std::random_device rd;
		std::mt19937 gen(rd());
		std::uniform_int_distribution<int> dist(0, 99);
		int random_number = dist(gen);

		

		if (_startSumon)
		{
			_SumonTime += deltaTime;

			if (!_soundPlay)
			{
				GET_SINGLE(SoundManager)->Play(L"Boss_Sumon");
				_soundPlay = true;
			}
				

			if (_SumonTime > 1.3f)
			{
				_startSumon = false;
				_soundPlay = false;
			}
			else
				return OBJ_NOEVENT;
		}

		if (!_info._isMark && _info._smashHit && !_isStun)
		{
			_info._smashHit = false;
		}

		if (_info._phinix)
		{
			_info._phinixDelay += deltaTime;

			if (_info._phinixDelay > 0.3f)
			{
				_info._phinix = false;
				_info._phinixDelay = 0.f;
			}

		}

		if (_canPattern)
		{
			_patternDelay += deltaTime;

			if (_patternCnt == 10)
				random_number = 0;

			if (_patternCnt == 11 && random_number % 4 == 0)
				random_number += rand() % 3 + 1;

			if (_patternDelay > 0.3f)
			{
				if (_loc == Location::Mid)
				{
					switch (random_number % 4)
					{
					case 0:
						_pattern = BossPattern::Pattern3;
						_createMark = true;
						break;
					case 1:
						_pattern = BossPattern::ToLT;
						_dstLength = (_PL.LeftTop - _info._pos).Length();
						break;
					case 2:
						_pattern = BossPattern::ToRT;
						_dstLength = (_PL.RightTop - _info._pos).Length();
						break;
					case 3:
						_pattern = BossPattern::ToLB;
						_dstLength = (_PL.LeftBottom - _info._pos).Length();
						break;
					case 4:
						_pattern = BossPattern::ToRB;
						_dstLength = (_PL.RightBottom - _info._pos).Length();
						break;
					default:
						_pattern = BossPattern::None;
						break;
					}
				}

				if (_loc == Location::RT)
				{
					switch (random_number % 4)
					{
					case 0:
						_pattern = BossPattern::Pattern1;
						_dstLength = (_PL.LeftTop - _info._pos).Length();
						_startPos = _info._pos;
						break;
					case 1:
						_pattern = BossPattern::ToMid;
						_dstLength = (_PL.Mid - _info._pos).Length();
						break;
					case 2:
						_pattern = BossPattern::ToLB;
						_dstLength = (_PL.LeftBottom - _info._pos).Length();
						break;
					case 3:
						_pattern = BossPattern::ToRB;
						_dstLength = (_PL.RightBottom - _info._pos).Length();
						break;
					default:
						_pattern = BossPattern::None;
						break;
					}
				}

				if (_loc == Location::LT)
				{
					switch (random_number % 4)
					{
					case 0:
						_pattern = BossPattern::Pattern2;
						_dstLength = (_PL.RightTop - _info._pos).Length();
						_startPos = _info._pos;
						break;
					case 1:
						_pattern = BossPattern::ToMid;
						_dstLength = (_PL.Mid - _info._pos).Length();
						break;
					case 2:
						_pattern = BossPattern::ToLB;
						_dstLength = (_PL.LeftBottom - _info._pos).Length();
						break;
					case 3:
						_pattern = BossPattern::ToRB;
						_dstLength = (_PL.RightBottom - _info._pos).Length();
						break;
					default:
						_pattern = BossPattern::None;
						break;
					}
				}

				if (_loc == Location::RB)
				{
					switch (random_number % 4)
					{
					case 0:
						_pattern = BossPattern::Pattern4;
						break;
					case 1:
						_pattern = BossPattern::ToMid;
						_dstLength = (_PL.Mid - _info._pos).Length();
						break;
					case 2:
						_pattern = BossPattern::ToLT;
						_dstLength = (_PL.LeftTop - _info._pos).Length();
						break;
					case 3:
						_pattern = BossPattern::ToRT;
						_dstLength = (_PL.RightTop - _info._pos).Length();
						break;
					}
				}

				if (_loc == Location::LB)
				{
					switch (random_number % 4)
					{
					case 0:
						_pattern = BossPattern::Pattern5;
						break;
					case 1:
						_pattern = BossPattern::ToMid;
						_dstLength = (_PL.Mid - _info._pos).Length();
						break;
					case 2:
						_pattern = BossPattern::ToLT;
						_dstLength = (_PL.LeftTop - _info._pos).Length();
						break;
					case 3:
						_pattern = BossPattern::ToRT;
						_dstLength = (_PL.RightTop - _info._pos).Length();
						break;
					}
				}
				_canPattern = false;
			}
			else
			{
				MoveHead();
				MoveHand();
			}
		}

		if (!_canPattern)
		{
			switch (_pattern)
			{
			case BossPattern::ToLT:
				ToLT();
				_patternCnt = 10;
				break;
			case BossPattern::ToRT:
				ToRT();
				_patternCnt = 10;
				break;
			case BossPattern::ToLB:
				ToLB();
				_patternCnt = 10;
				break;
			case BossPattern::ToRB:
				ToRB();
				_patternCnt = 10;
				break;
			case BossPattern::ToMid:
				ToMid();
				_patternCnt = 10;
				break;
			case BossPattern::Pattern1:
				Pattern1();
				_patternCnt++;
				break;
			case BossPattern::Pattern2:
				Pattern2();
				_patternCnt++;
				break;
			case BossPattern::Pattern3:
				Pattern3();
				_patternCnt = 11;
				break;
			case BossPattern::Pattern4:
				Pattern4();
				_patternCnt = 11;
				break;
			case BossPattern::Pattern5:
				Pattern5();
				_patternCnt = 11;
				break;
			case BossPattern::None:
				MoveHead();
				MoveHand();
				break;
			}
		}
	}

	PartsUpdate();

	if (_info._hp <= 0)
	{
		_info._hp = 0;
		_isDead = true;

		if (_DeadTime == 0.f)
		{
			DeadEffect();
			GET_SINGLE(Camera)->StartShake(0.1f, Strength::Big);
			static_cast<BossHead*>(_Head)->SetHead(Heads::Groggy);
			static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Stand);
			static_cast<RightHand*>(_rightHand)->SetHands(Hands::Stand);


			for (int i = 0; i < 100; i++)
			{
				Object* blood_Fly = new Blood_Fly;
				blood_Fly->SetPos(_info._pos.x, _info._pos.y);
				blood_Fly->Init();
				blood_Fly->SetSpeed(800.f);
				GET_SINGLE(ObjectManager)->Add(EFFECT, blood_Fly);
			}
		}

		_DeadTime += deltaTime;

		if (_DeadTime > 0.7f)
		{
			_Head->SetHp(0);
			_leftHand->SetHp(0);
			_rightHand->SetHp(0);

			return OBJ_DEAD;
		}
	}

	return OBJ_NOEVENT;
}

void Boss::Late_Update()
{
}

void Boss::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	if(!_startSumon)
		Super::Render(_renderTarget);
}

void Boss::Release()
{
}

void Boss::HitEffect(Vector player_pos)
{
	POINT TempMousePos = GET_SINGLE(InputManager)->GetMousePos();
	Vector MousePos = { (float)TempMousePos.x, (float)TempMousePos.y };

	Object* bodyEffect = new Boss_BodyEffect;
	bodyEffect->Init();
	bodyEffect->SetPos(_info._pos.x, _info._pos.y);
	GET_SINGLE(ObjectManager)->Add(HIT_EFFECT, bodyEffect);

	Object* headEffect = new HeadEffect;
	static_cast<HeadEffect*>(headEffect)->SetHead(static_cast<BossHead*>(_Head)->GetHead());
	headEffect->Init();
	headEffect->SetPos(_headPos.x, _headPos.y);
	GET_SINGLE(ObjectManager)->Add(HIT_EFFECT, headEffect);

	Object* lefthandEffect = new LeftHandEffect;
	static_cast<LeftHandEffect*>(lefthandEffect)->SetHand(static_cast<LeftHand*>(_leftHand)->GetHand());
	lefthandEffect->Init();
	lefthandEffect->SetAngle(_leftHand->GetAngle());
	lefthandEffect->SetPos(_leftHandPos.x, _leftHandPos.y);
	GET_SINGLE(ObjectManager)->Add(HIT_EFFECT, lefthandEffect);

	Object* rightHandEffect = new RightHandEffect;
	static_cast<RightHandEffect*>(rightHandEffect)->SetHand(static_cast<RightHand*>(_rightHand)->GetHand());
	rightHandEffect->Init();
	rightHandEffect->SetAngle(_rightHand->GetAngle());
	rightHandEffect->SetFlip(_rightHand->GetFlip());
	rightHandEffect->SetPos(_rightHandPos.x, _rightHandPos.y);
	GET_SINGLE(ObjectManager)->Add(HIT_EFFECT, rightHandEffect);

	Vector effectDir = { MousePos.x - player_pos.x, MousePos.y - player_pos.y };
	effectDir.Normalize();
	float effectAngle = atan2(effectDir.y, effectDir.x) * 180.f / PI;

	Object* hitEffect = new Boss_HitEffect;
	hitEffect->SetAngle(effectAngle);
	hitEffect->Init();
	hitEffect->SetPos(_info._pos.x + effectDir.x * 90, _info._pos.y + effectDir.y * 60);
	GET_SINGLE(ObjectManager)->Add(HIT_EFFECT, hitEffect);
}

void Boss::LoadResource()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"Boss_0", L"Sprite\\Boss\\boss_0.png");
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_10", L"Sprite\\Common\\common_10.png");
}

void Boss::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Boss_0");
	
	GET_SINGLE(ResourceManager)->CreateSprite(L"Boss_Body", tex, 0, 144, 112, 80);

}

void Boss::PartsUpdate()
{
	_Head->SetPos(_headPos.x, _headPos.y);
	_leftHand->SetPos(_leftHandPos.x, _leftHandPos.y);
	_rightHand->SetPos(_rightHandPos.x, _rightHandPos.y);
}

void Boss::ToRT()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	float g = 15.f;

	if (_info._pos != _PL.RightTop)
	{
		_dir = _PL.RightTop - _info._pos;
		_dir.Normalize();

		Vector prevPos = _info._pos;
		float prevDist = (_PL.RightTop - prevPos).Length();

		if (prevDist > _dstLength / 2)
		{
			_info._speed += g * deltaTime;

			_info._pos += _dir * _info._speed;
		}                  
		else
		{
			_info._speed -= g * deltaTime;

			_info._pos += _dir * _info._speed;
		}

		MoveHead();
		MoveHand();
		
		float nowDist = (_PL.RightTop - _info._pos).Length();

		if (nowDist > prevDist)
			_info._pos = _PL.RightTop;
	}

	if (_info._pos == _PL.RightTop)
	{
		_loc = Location::RT;
		_pattern = BossPattern::None;
		_canPattern = true;
		_patternDelay = 0.f;
		_info._speed = 0.f;
	}
}

void Boss::ToLT()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	float g = 15.f;

	if (_info._pos != _PL.LeftTop)
	{
		_dir = _PL.LeftTop - _info._pos;
		_dir.Normalize();

		Vector prevPos = _info._pos;
		float prevDist = (_PL.LeftTop - prevPos).Length();

		if (prevDist > _dstLength / 2)
		{
			_info._speed += g * deltaTime;

			_info._pos += _dir * _info._speed;
		}
		else
		{
			_info._speed -= g * deltaTime;

			_info._pos += _dir * _info._speed;
		}

		MoveHead();
		MoveHand();

		float nowDist = (_PL.LeftTop - _info._pos).Length();

		if (nowDist > prevDist)
			_info._pos = _PL.LeftTop;
	}

	if (_info._pos == _PL.LeftTop)
	{
		_loc = Location::LT;
		_pattern = BossPattern::None;
		_canPattern = true;
		_patternDelay = 0.f;
		_info._speed = 0.f;
	}
}

void Boss::ToLB()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	float g = 15.f;

	if (_info._pos != _PL.LeftBottom)
	{
		_dir = _PL.LeftBottom - _info._pos;
		_dir.Normalize();

		Vector prevPos = _info._pos;
		float prevDist = (_PL.LeftBottom - prevPos).Length();

		if (prevDist > _dstLength / 2)
		{
			_info._speed += g * deltaTime;

			_info._pos += _dir * _info._speed;
		}
		else
		{
			_info._speed -= g * deltaTime;

			_info._pos += _dir * _info._speed;
		}

		MoveHead();
		MoveHand();

		float nowDist = (_PL.LeftBottom - _info._pos).Length();

		if (nowDist > prevDist)
			_info._pos = _PL.LeftBottom;
	}

	if (_info._pos == _PL.LeftBottom)
	{
		_loc = Location::LB;
		_pattern = BossPattern::None;
		_canPattern = true;
		_patternDelay = 0.f;
		_info._speed = 0.f;
	}
}

void Boss::ToRB()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	float g = 15.f;

	if (_info._pos != _PL.RightBottom)
	{
		_dir = _PL.RightBottom - _info._pos;
		_dir.Normalize();

		Vector prevPos = _info._pos;
		float prevDist = (_PL.RightBottom - prevPos).Length();

		if (prevDist > _dstLength / 2)
		{
			_info._speed += g * deltaTime;

			_info._pos += _dir * _info._speed;
		}
		else
		{
			_info._speed -= g * deltaTime;

			_info._pos += _dir * _info._speed;
		}

		MoveHead();
		MoveHand();

		float nowDist = (_PL.RightBottom - _info._pos).Length();

		if (nowDist > prevDist)
			_info._pos = _PL.RightBottom;
	}

	if (_info._pos == _PL.RightBottom)
	{
		_loc = Location::RB;
		_pattern = BossPattern::None;
		_canPattern = true;
		_patternDelay = 0.f;
		_info._speed = 0.f;
	}
}

void Boss::ToMid()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	float g = 15.f;

	if (_info._pos != _PL.Mid)
	{
		_dir = _PL.Mid - _info._pos;
		_dir.Normalize();

		Vector prevPos = _info._pos;
		float prevDist = (_PL.Mid - prevPos).Length();

		if (prevDist > _dstLength / 2)
		{
			_info._speed += g * deltaTime;

			_info._pos += _dir * _info._speed;
		}
		else
		{
			_info._speed -= g * deltaTime;

			_info._pos += _dir * _info._speed;
		}

		MoveHead();
		MoveHand();

		float nowDist = (_PL.Mid - _info._pos).Length();

		if (nowDist > prevDist)
			_info._pos = _PL.Mid;
	}

	if (_info._pos == _PL.Mid)
	{
		_loc = Location::Mid;
		_pattern = BossPattern::None;
		_canPattern = true;
		_patternDelay = 0.f;
		_info._speed = 0.f;
	}
}

void Boss::Pattern1()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_patternTime1 += deltaTime;

	float g = 5.f;

	_dir = _PL.LeftTop - _info._pos;
	_dir.Normalize();

	Vector prevPos = _info._pos;
	float prevDist = (_PL.LeftTop - prevPos).Length();

	if (_patternTime1 < 0.15f)
	{
		static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Up);
		static_cast<RightHand*>(_rightHand)->SetHands(Hands::Up);

		_headPos.y += _partsSpeed / 2;
		_leftHandPos.y -= _partsSpeed * 5;
		_rightHandPos.y -=  _partsSpeed * 5;

		_headLength = _headPos.y - (_info._pos.y - 70.f);
		_handLength = _info._pos.y + 35.f - _leftHandPos.y;
		_handLengthx = _info._pos.x - _leftHandPos.x;

		GET_SINGLE(Camera)->StartShake(2.f);


	}
	if (_patternTime1 > 0.2f && _info._pos != _PL.LeftTop)
	{
		if (!_soundPlay)
		{
			GET_SINGLE(SoundManager)->Play(L"RoundAttack1");
			_soundPlay = true;
		}

		if ((float)_info._hp / (float)_info._maxHp > 0.5f)
		{
			static_cast<RightHand*>(_rightHand)->CreateBullet({ 0, 1 }, 90.f);

			if (_patternTime1 > 0.3)
			{
				static_cast<LeftHand*>(_leftHand)->CreateBullet({ 0, 1 }, 90.f);
			}
		}
		else
		{	
			static_cast<RightHand*>(_rightHand)->CreateBullet2({ 0, 1 });

			if (_patternTime1 > 0.3)
			{
				static_cast<LeftHand*>(_leftHand)->CreateBullet2({ 0, 1 });
			}

			if (_patternTime1 < 1.2f)
			{
				static_cast<RightHand*>(_rightHand)->CreateBullet({ 0, 1 }, 90.f);
			}

			if (_patternTime1 > 0.8f)
			{
				static_cast<LeftHand*>(_leftHand)->CreateBullet({ 0, 1 }, 90.f);
			}
		}

		

		if (prevDist > _dstLength / 2)
		{
			_info._speed += g * deltaTime;

			_info._pos += _dir * _info._speed;
		}
		else
		{
			_info._speed -= g * deltaTime;

			_info._pos += _dir * _info._speed;
		}

		float t = 1.f - (prevDist / _dstLength);

		if (t < 0.f) t = 0.f;
		if (t > 1.f) t = 1.f;

		float arcHeight = 100.f;
		float arc = sinf(3.14159f * t) * arcHeight;

		_info._pos.y = _startPos.y - arc;

		_headPos.x = _info._pos.x;
		_leftHandPos.x = _info._pos.x - _handLengthx;
		_rightHandPos.x = _info._pos.x + _handLengthx;

		_headPos.y = _info._pos.y - 70.f + _headLength;
		_leftHandPos.y = _info._pos.y + 35.f - _handLength;
		_rightHandPos.y = _info._pos.y + 35.f - _handLength;

		float nowDist = (_PL.LeftTop - _info._pos).Length();

		if (nowDist > prevDist)
			_info._pos = _PL.LeftTop;
	}

	if (_info._pos == _PL.LeftTop)
	{
		_patternTime3 += deltaTime;

		if (_patternTime3 < 0.15f)
		{
			_headPos.y -= _partsSpeed / 2;
			_leftHandPos.y += _partsSpeed * 5;
			_rightHandPos.y += _partsSpeed * 5 ;
		}
		else
		{
			_loc = Location::LT;
			_pattern = BossPattern::None;
			_canPattern = true;
			_patternDelay = 0.f;
			_info._speed = 0.f;

			static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Stand);
			static_cast<RightHand*>(_rightHand)->SetHands(Hands::Stand);

			_patternTime1 = 0.f;
			_patternTime2 = 0.f;
			_patternTime3 = 0.f;
			_soundPlay = false;
		}
	}
}

void Boss::Pattern2()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_patternTime1 += deltaTime;

	float g = 5.f;

	_dir = _PL.RightTop - _info._pos;
	_dir.Normalize();

	Vector prevPos = _info._pos;
	float prevDist = (_PL.RightTop - prevPos).Length();

	if (_patternTime1 < 0.15f)
	{
		static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Up);
		static_cast<RightHand*>(_rightHand)->SetHands(Hands::Up);

		_headPos.y += _partsSpeed / 2;
		_leftHandPos.y -= _partsSpeed * 5;
		_rightHandPos.y -= _partsSpeed * 5;

		_headLength = _headPos.y - (_info._pos.y - 70.f);
		_handLength = _info._pos.y + 35.f - _leftHandPos.y;
		_handLengthx = _info._pos.x - _leftHandPos.x;

		GET_SINGLE(Camera)->StartShake(2.f);


	}
	if (_patternTime1 > 0.2f && _info._pos != _PL.RightTop)
	{
		if (!_soundPlay)
		{
			GET_SINGLE(SoundManager)->Play(L"RoundAttack1");
			_soundPlay = true;
		}

		if ((float)_info._hp / (float)_info._maxHp > 0.5f)
		{
			static_cast<LeftHand*>(_leftHand)->CreateBullet({ 0, 1 }, 90.f);

			if (_patternTime1 > 0.3)
			{
				static_cast<RightHand*>(_rightHand)->CreateBullet({ 0, 1 }, 90.f);
			}
		}
		else
		{
			static_cast<LeftHand*>(_leftHand)->CreateBullet2({ 0, 1 });

			if (_patternTime1)
			{
				static_cast<RightHand*>(_rightHand)->CreateBullet2({ 0, 1 });
			}

			if (_patternTime1 < 1.2f)
			{
				static_cast<LeftHand*>(_leftHand)->CreateBullet({ 0, 1 }, 90.f);
			}

			if (_patternTime1 > 0.8f)
			{
				static_cast<RightHand*>(_rightHand)->CreateBullet({ 0, 1 }, 90.f);
			}
		}

		if (prevDist > _dstLength / 2)
		{
			_info._speed += g * deltaTime;

			_info._pos += _dir * _info._speed;
		}
		else
		{
			_info._speed -= g * deltaTime;

			_info._pos += _dir * _info._speed;
		}

		float t = 1.f - (prevDist / _dstLength);

		if (t < 0.f) t = 0.f;
		if (t > 1.f) t = 1.f;

		float arcHeight = 100.f;
		float arc = sinf(3.14159f * t) * arcHeight;

		_info._pos.y = _startPos.y - arc;

		_headPos.x = _info._pos.x;
		_leftHandPos.x = _info._pos.x - _handLengthx;
		_rightHandPos.x = _info._pos.x + _handLengthx;

		_headPos.y = _info._pos.y - 70.f + _headLength;
		_leftHandPos.y = _info._pos.y + 35.f - _handLength;
		_rightHandPos.y = _info._pos.y + 35.f - _handLength;

		float nowDist = (_PL.RightTop - _info._pos).Length();

		if (nowDist > prevDist)
			_info._pos = _PL.RightTop;
	}

	if (_info._pos == _PL.RightTop)
	{
		_patternTime3 += deltaTime;

		if (_patternTime3 < 0.15f)
		{
			_headPos.y -= _partsSpeed / 2;
			_leftHandPos.y += _partsSpeed * 5;
			_rightHandPos.y += _partsSpeed * 5;
		}
		else
		{
			_loc = Location::RT;
			_pattern = BossPattern::None;
			_canPattern = true;
			_patternDelay = 0.f;
			_info._speed = 0.f;

			static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Stand);
			static_cast<RightHand*>(_rightHand)->SetHands(Hands::Stand);

			_patternTime1 = 0.f;
			_patternTime2 = 0.f;
			_patternTime3 = 0.f;

			_soundPlay = false;
		}
	}
}

void Boss::Pattern3()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_patternTime1 += deltaTime;

	if (_createMark)
	{
		Object* markEffect = new MarkEffect;
		markEffect->SetPos(_headPos.x, _headPos.y - 60.f);
		markEffect->Init();
		GET_SINGLE(ObjectManager)->Add(EFFECT, markEffect);

		_createMark = false;

		_info._isMark = true;
	}

	if (_info._isMark && _info._smashHit && _patternTime1 < 0.7f)
	{
		_isStun = true;
		_info._isMark = false;
		GET_SINGLE(SceneManager)->Stop(0.2f);
	}

	if (_isStun)
	{
		_stunDelay += deltaTime;

		static_cast<BossHead*>(_Head)->SetHead(Heads::Groggy);
		static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Stand);
		static_cast<RightHand*>(_rightHand)->SetHands(Hands::Stand);

		if(_info._smashHit)
			SmashHit();

		_headPos.x = _info._pos.x;
		_headPos.y = _info._pos.y - 70.f;

		_leftHandPos.x = _info._pos.x - 95.f;
		_leftHandPos.y = _info._pos.y + 35.f;

		_rightHandPos.x = _info._pos.x + 95.f;
		_rightHandPos.y = _info._pos.y + 35.f;

		if (_stunDelay > 1.5f)
		{
  			_isStun = false;
			static_cast<BossHead*>(_Head)->SetHead(Heads::Stand);
			_patternTime1 = 1.8f;
			_patternTime2 = 0.2f;
			_stunDelay = 0.f;
			_smashSpeed = 1400.f;
		}

		static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision(this);
	}
	else
	{
		if (_patternTime1 < 0.15f)
		{
			//if (!_soundPlay)
			//{
			//	GET_SINGLE(SoundManager)->Play(L"MiddleAttack");

			//	_soundPlay = false;
			//}
			static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Side);
			static_cast<RightHand*>(_rightHand)->SetHands(Hands::Side);

			_headPos.y -= _partsSpeed;
			_leftHandPos.x -= _partsSpeed * 2;
			_rightHandPos.x += _partsSpeed * 2;
			_leftHandPos.y -= _partsSpeed * 2;
			_rightHandPos.y -= _partsSpeed * 2;
		}
		else if (_patternTime1 > 0.15 && _patternTime1 < 0.7)
		{
			if (effect1)
			{
				Object* elcEffect1_L = new ElectroEffect_1;
				elcEffect1_L->SetPos(_leftHandPos.x, _leftHandPos.y);
				elcEffect1_L->Init();
				elcEffect1_L->SetSize(80.f, 80.f);
				GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_L);

				Object* elcEffect1_R = new ElectroEffect_1;
				elcEffect1_R->SetPos(_rightHandPos.x, _rightHandPos.y);
				elcEffect1_R->Init();
				elcEffect1_R->SetSize(80.f, 80.f);
				GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_R);

				effect1 = false;
			}
			if (_patternTime1 > 0.35 && effect2)
			{
				Object* elcEffect1_L = new ElectroEffect_1;
				elcEffect1_L->SetPos(_leftHandPos.x, _leftHandPos.y);
				elcEffect1_L->Init();
				elcEffect1_L->SetSize(80.f, 80.f);
				GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_L);

				Object* elcEffect1_R = new ElectroEffect_1;
				elcEffect1_R->SetPos(_rightHandPos.x, _rightHandPos.y);
				elcEffect1_R->Init();
				elcEffect1_R->SetSize(80.f, 80.f);
				GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_R);

				effect2 = false;
			}
		}
		else if (_patternTime1 > 0.85 && _patternTime1 < 1.0)
		{
			if ((float)_info._hp / (float)_info._maxHp > 0.5f)
				GET_SINGLE(Camera)->StartShake(1.0f, Strength::Middle);
			else
				GET_SINGLE(Camera)->StartShake(1.0f, Strength::Big);

			_headPos.y += _partsSpeed * 2;
			_leftHandPos.x += _partsSpeed * 5.5;
			_rightHandPos.x -= _partsSpeed * 5.5;
			_leftHandPos.y += _partsSpeed * 4;
			_rightHandPos.y += _partsSpeed * 4;

			_info._isMark = false;
		}
		else if (_patternTime1 > 1.0 && _patternTime1 < 1.7)
		{
			if ((float)_info._hp / (float)_info._maxHp > 0.5f)
			{
				CreateBulletOnce();
			}
			else
			{
				CreateBullet();
			}

			if (effect3)
			{
				if ((float)_info._hp / (float)_info._maxHp < 0.5f)
				{
					Object* blackOutEffect = new BlackOutEffect;
					blackOutEffect->Init();
					blackOutEffect->SetPos(WINCX / 2, WINCY / 2);
					GET_SINGLE(ObjectManager)->Add(EFFECT, blackOutEffect);
				}

				Object* bigCrashEffect = new BigCrashEffect;
				bigCrashEffect->Init();
				bigCrashEffect->SetPos(_info._pos.x, _leftHandPos.y);
				GET_SINGLE(ObjectManager)->Add(EFFECT, bigCrashEffect);

				effect3 = false;
			}
			if (effect4 && _patternTime1 > 1.2)
			{
				if ((float)_info._hp / (float)_info._maxHp < 0.5f)
				{
					Object* tinglingEffect_1 = new TinglingEffect_1;
					tinglingEffect_1->SetSize(360.f, 140.f);
					tinglingEffect_1->Init();
					tinglingEffect_1->SetPos(_info._pos.x - 200.f, _leftHandPos.y);
					tinglingEffect_1->SetAngle(180.f);
					GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_1);

					Object* tinglingEffect_2 = new TinglingEffect_2;
					tinglingEffect_2->SetSize(360.f, 140.f);
					tinglingEffect_2->Init();
					tinglingEffect_2->SetPos(_info._pos.x + 200.f, _leftHandPos.y);
					GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_2);
				}

				effect4 = false;
			}
		}

		if (_patternTime1 > 1.7f)
		{
			_patternTime2 += deltaTime;

			if (_patternTime2 < 0.15f)
			{
				_headPos.y -= _partsSpeed;
				_leftHandPos.x -= _partsSpeed * 3.5;
				_rightHandPos.x += _partsSpeed * 3.5;
				_leftHandPos.y -= _partsSpeed * 2;
				_rightHandPos.y -= _partsSpeed * 2;
			}
			else
			{
				_loc = Location::Mid;
				_pattern = BossPattern::None;
				_canPattern = true;
				_patternDelay = 0.f;
				_info._speed = 0.f;

				static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Stand);
				static_cast<RightHand*>(_rightHand)->SetHands(Hands::Stand);

				_patternTime1 = 0.f;
				_patternTime2 = 0.f;
				_patternTime3 = 0.f;

				effect1 = true;
				effect2 = true;
				effect3 = true;
				effect4 = true;
				effect5 = true;

				_bulletDelay = 0.f;
				_bulletCnt = 0;
			}
		}
	}


	
}

void Boss::Pattern4()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_patternTime1 += deltaTime;

	float g = 20.f;

	Vector playerPos = {};
	if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
	{
		playerPos = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front()->GetPos();
	}

	_dir = { 0, playerPos.y - _info._pos.y };
	_dir.Normalize();

	if (_patternTime1 < 0.2f)
	{
		if (!_soundPlay)
		{
			GET_SINGLE(SoundManager)->Play(L"RockAttack1");

			_soundPlay = true;
		}

		static_cast<RightHand*>(_rightHand)->SetHands(Hands::Attack);

		_info._pos.y += _partsSpeed;
		_headPos.y += _partsSpeed;
		_rightHandPos.y += _partsSpeed;
		_leftHandPos.y += _partsSpeed;

		_handLengthx = _rightHandPos.x - _info._pos.x;
	}
	if (_patternTime1 > 0.3f && _patternTime1 < 0.5)
	{


		static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Ready);
		static_cast<BossHead*>(_Head)->SetHead(Heads::Left);

		if (_patternTime1 < 0.4f)
		{
			_gSpeed += g * deltaTime;
		}
		else
		{
			_gSpeed -= g * deltaTime;
		}

		_rightHandPos.x += _gSpeed * 2;
		_rightHandPos.y -= _gSpeed * 2;
		_headPos.x -= _gSpeed / 2;
		_headPos.y += _gSpeed / 2;

		_info._pos.x -= _gSpeed;
		_headPos.x -= _gSpeed;
		_rightHandPos.x -= _gSpeed;
		_leftHandPos.x -= _gSpeed;
	}

	if (_patternTime1 > 0.3f && _patternTime1 < 0.8)
	{
		if (abs(playerPos.y - _info._pos.y) > 2.f)
		{
			_info._pos += _dir * 500.f * deltaTime;
			_headPos += _dir * 500.f * deltaTime;
			_rightHandPos += _dir * 500.f * deltaTime;
			_leftHandPos += _dir * 500.f * deltaTime;
		}

		if (effect1)
		{
			Object* elcEffect1_R = new ElectroEffect_1;
			elcEffect1_R->SetPos(_rightHandPos.x, _rightHandPos.y);
			elcEffect1_R->Init();
			elcEffect1_R->SetSize(80.f, 80.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_R);

			effect1 = false;
		}

		_dstLength = _info._pos.x - 260.f;
	}

	if (_patternTime1 > 0.8f && _patternTime1 < 1.0)
	{
		if (effect2)
		{
			Object* elcEffect1_R = new ElectroEffect_1;
			elcEffect1_R->SetPos(_rightHandPos.x, _rightHandPos.y);
			elcEffect1_R->Init();
			elcEffect1_R->SetSize(80.f, 80.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_R);

			effect2 = false;
		}

		if (_patternTime1 < 0.9f)
		{
			_gSpeed += g * deltaTime;
		}
		else
		{
			_gSpeed -= g * deltaTime;
		}
		

		_info._pos.x += _gSpeed;
		_headPos.x += _gSpeed;
		_rightHandPos.x += _gSpeed;
		_leftHandPos.x += _gSpeed;

		_leftHandPos.x += _gSpeed / 4;
		_leftHandPos.y -= _gSpeed / 2;

		_headPos.x += _gSpeed / 2; 
		_headPos.y -= _gSpeed / 2;
	}

	Vector destPos = { 260.f ,_info._pos.y };
	if (_patternTime1 > 0.8f && _rightHandPos != destPos && _patternTime1 < 1.4f)
	{
		// ÀÌÆåÆ®
		if (effect4)
		{
			Object* tinglingEffect_1 = new TinglingEffect_1;
			tinglingEffect_1->SetSize(200.f, 80.f);
			tinglingEffect_1->Init();
			tinglingEffect_1->SetPos(900.f, _rightHandPos.y - 20.f);
			tinglingEffect_1->SetAngle(180.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_1);

			Object* tinglingEffect_2 = new TinglingEffect_2;
			tinglingEffect_2->SetSize(200.f, 80.f);
			tinglingEffect_2->Init();
			tinglingEffect_2->SetPos(1100.f, _rightHandPos.y);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_2);

			effect4 = false;
		}
	
		if (effect5 && _patternTime1 > 0.9)
		{
			Object* tinglingEffect_1 = new TinglingEffect_1;
			tinglingEffect_1->SetSize(200.f, 80.f);
			tinglingEffect_1->Init();
			tinglingEffect_1->SetPos(580.f, _rightHandPos.y + 20.f);
			tinglingEffect_1->SetAngle(180.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_1);

			Object* tinglingEffect_2 = new TinglingEffect_2;
			tinglingEffect_2->SetSize(200.f, 80.f);
			tinglingEffect_2->Init();
			tinglingEffect_2->SetPos(780.f, _rightHandPos.y);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_2);

			effect5 = false;
		}

		if (effect6 && _patternTime1 > 1.0)
		{
			Object* tinglingEffect_1 = new TinglingEffect_1;
			tinglingEffect_1->SetSize(200.f, 80.f);
			tinglingEffect_1->Init();
			tinglingEffect_1->SetPos(260.f, _rightHandPos.y);
			tinglingEffect_1->SetAngle(180.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_1);

			Object* tinglingEffect_2 = new TinglingEffect_2;
			tinglingEffect_2->SetSize(200.f, 80.f);
			tinglingEffect_2->Init();
			tinglingEffect_2->SetPos(460.f, _rightHandPos.y);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_2);

			effect6 = false;
		}

		float g = 250.f;

		_dir = (destPos - _rightHandPos);
		_dir.Normalize();

		Vector prevPos = _rightHandPos;
		float prevDist = (destPos - prevPos).Length();

		if (prevDist > _dstLength / 2)
		{
			_info._speed += g * deltaTime;

			_rightHandPos += _dir * _info._speed;
		}
		else
		{
			_info._speed -= g * deltaTime;

			_rightHandPos += _dir * _info._speed;
		}

		float nowDist = (destPos - _rightHandPos).Length();

		if (nowDist > prevDist)
		{
			if (effect3)
			{
				Object* elcEffect1_R = new ElectroEffect_1;
				elcEffect1_R->SetPos(_rightHandPos.x, _rightHandPos.y);
				elcEffect1_R->Init();
				elcEffect1_R->SetSize(80.f, 80.f);
				GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_R);

				effect3 = false;
			}
			static_cast<RightHand*>(_rightHand)->SetHands(Hands::Hit);

			if ((float)_info._hp / (float)_info._maxHp < 0.5)
				GET_SINGLE(Camera)->StartShake(0.3f, Strength::Big);
			else
				GET_SINGLE(Camera)->StartShake(0.2f, Strength::Middle);

			_rightHandPos = destPos;
			_startPos = { _info._pos.x + _handLengthx, _info._pos.y + 35.f };
			_dstLength = (_startPos - _rightHandPos).Length();
			_info._speed = 0.f;
		}

		Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

		if (GET_SINGLE(CollisionManager)->OnlyCheck(player, _rightHand))
		{
			static_cast<Player*>(player)->GetUnHit() = true;
			player->CalcHp(-1);
		}
	}

	if ((float)_info._hp / (float)_info._maxHp < 0.5)
	{
		if (_rightHandPos == destPos && _patternTime1 < 1.4f)
		{
			Pattern4Bullet();
		}
	}


	if (_patternTime1 > 1.4f && _patternTime1 < 1.6f)
	{
		static_cast<RightHand*>(_rightHand)->SetHands(Hands::Attack);

		if (_patternTime1 < 1.5f)
		{
			_gSpeed += g * deltaTime;
		}
		else
		{
			_gSpeed -= g * deltaTime;
		}
		_info._pos.x -= _gSpeed / 2;
		_headPos.x -= _gSpeed / 2;
		_rightHandPos.x -= _gSpeed / 2;
		_leftHandPos.x -= _gSpeed / 2;

		_leftHandPos.x -= _gSpeed / 4;
		_leftHandPos.y += _gSpeed / 2;
	}
	if (_patternTime1 > 1.4f && _rightHandPos != _startPos)
	{
		_startPos = { _info._pos.x + _handLengthx, _info._pos.y + 35.f };
		
		float g = 50.f;

		if ((float)_info._hp / (float)_info._maxHp < 0.5)
			g = 150.f;


		if (_rightHandPos != _startPos)
		{
			_dir = (_startPos - _rightHandPos);
			_dir.Normalize();

			Vector prevPos = _rightHandPos;
			float prevDist = (_startPos - prevPos).Length();

			if (prevDist > _dstLength / 2)
			{
				_info._speed += g * deltaTime;

				_rightHandPos += _dir * _info._speed;
			}
			else
			{
				_info._speed -= g * deltaTime;

				_rightHandPos += _dir * _info._speed;
			}

			float nowDist = (_startPos - _rightHandPos).Length();

			if (nowDist > prevDist)
				_rightHandPos = _startPos;
		}
	}

	if (_patternTime1 > 1.6f && _rightHandPos == _startPos)
	{
		{
			_loc = Location::RB;
			_pattern = BossPattern::None;
			_canPattern = true;
			_patternDelay = 0.f;
			_info._speed = 0.f;

			static_cast<BossHead*>(_Head)->SetHead(Heads::Stand);
			static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Stand);
			static_cast<RightHand*>(_rightHand)->SetHands(Hands::Stand);

			_patternTime1 = 0.f;
			_patternTime2 = 0.f;
			_patternTime3 = 0.f;

			effect1 = true;
			effect2 = true;
			effect3 = true;
			effect4 = true;
			effect5 = true;
			effect6 = true;
			effect7 = true;
			effect8 = true;

			_bulletDelay = 0.f;
			_bulletCnt = 0;
			_gSpeed = 0.f;

			_startPos = {};
			_soundPlay = false;
		}
	}
}

void Boss::Pattern5()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_patternTime1 += deltaTime;

	float g = 20.f;

	Vector playerPos = {};
	if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
	{
		playerPos = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front()->GetPos();
	}

	_dir = { 0, playerPos.y - _info._pos.y };
	_dir.Normalize();

	if (_patternTime1 < 0.2f)
	{
		if (!_soundPlay)
		{
			GET_SINGLE(SoundManager)->Play(L"RockAttack1");

			_soundPlay = true;
		}

		static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Attack);

		_info._pos.y += _partsSpeed;
		_headPos.y += _partsSpeed;
		_rightHandPos.y += _partsSpeed;
		_leftHandPos.y += _partsSpeed;

		_handLengthx = _leftHandPos.x - _info._pos.x;
	}
	if (_patternTime1 > 0.3f && _patternTime1 < 0.5)
	{


		static_cast<RightHand*>(_rightHand)->SetHands(Hands::Ready);
		static_cast<BossHead*>(_Head)->SetHead(Heads::Right);

		if (_patternTime1 < 0.4f)
		{
			_gSpeed += g * deltaTime;
		}
		else
		{
			_gSpeed -= g * deltaTime;
		}

		_leftHandPos.x -= _gSpeed * 2;
		_leftHandPos.y -= _gSpeed * 2;

		_headPos.x += _gSpeed / 2;
		_headPos.y += _gSpeed / 2;

		_info._pos.x += _gSpeed;
		_headPos.x += _gSpeed;
		_rightHandPos.x += _gSpeed;
		_leftHandPos.x += _gSpeed;
	}

	if (_patternTime1 > 0.3f && _patternTime1 < 0.8)
	{
		if (abs(playerPos.y - _info._pos.y) > 2.f)
		{
			_info._pos += _dir * 500.f * deltaTime;
			_headPos += _dir * 500.f * deltaTime;
			_rightHandPos += _dir * 500.f * deltaTime;
			_leftHandPos += _dir * 500.f * deltaTime;
		}

		if (effect1)
		{
			Object* elcEffect1_R = new ElectroEffect_1;
			elcEffect1_R->SetPos(_leftHandPos.x, _leftHandPos.y);
			elcEffect1_R->Init();
			elcEffect1_R->SetSize(80.f, 80.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_R);

			effect1 = false;
		}

		_dstLength = _info._pos.x + 260.f;
	}

	if (_patternTime1 > 0.8f && _patternTime1 < 1.0)
	{
		if (effect2)
		{
			Object* elcEffect1_R = new ElectroEffect_1;
			elcEffect1_R->SetPos(_leftHandPos.x, _leftHandPos.y);
			elcEffect1_R->Init();
			elcEffect1_R->SetSize(80.f, 80.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_R);

			effect2 = false;
		}

		if (_patternTime1 < 0.9f)
		{
			_gSpeed += g * deltaTime;
		}
		else
		{
			_gSpeed -= g * deltaTime;
		}


		_info._pos.x -= _gSpeed;
		_headPos.x -= _gSpeed;
		_rightHandPos.x -= _gSpeed;
		_leftHandPos.x -= _gSpeed;

		_rightHandPos.x += _gSpeed / 4;
		_rightHandPos.y -= _gSpeed / 2;

		_headPos.x -= _gSpeed / 2;
		_headPos.y -= _gSpeed / 2;
	}

	Vector destPos = { WINCX - 260.f ,_info._pos.y };
	if (_patternTime1 > 0.8f && _leftHandPos != destPos && _patternTime1 < 1.4f)
	{
		// ÀÌÆåÆ®
		if (effect6 && _patternTime1 > 1.0)
		{
			Object* tinglingEffect_1 = new TinglingEffect_1;
			tinglingEffect_1->SetSize(200.f, 80.f);
			tinglingEffect_1->Init();
			tinglingEffect_1->SetPos(900.f, _leftHandPos.y - 20.f);
			tinglingEffect_1->SetAngle(180.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_1);

			Object* tinglingEffect_2 = new TinglingEffect_2;
			tinglingEffect_2->SetSize(200.f, 80.f);
			tinglingEffect_2->Init();
			tinglingEffect_2->SetPos(1100.f, _leftHandPos.y);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_2);

			effect6 = false;
		}

		if (effect5 && _patternTime1 > 0.9)
		{
			Object* tinglingEffect_1 = new TinglingEffect_1;
			tinglingEffect_1->SetSize(200.f, 80.f);
			tinglingEffect_1->Init();
			tinglingEffect_1->SetPos(580.f, _leftHandPos.y + 20.f);
			tinglingEffect_1->SetAngle(180.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_1);

			Object* tinglingEffect_2 = new TinglingEffect_2;
			tinglingEffect_2->SetSize(200.f, 80.f);
			tinglingEffect_2->Init();
			tinglingEffect_2->SetPos(780.f, _leftHandPos.y);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_2);

			effect5 = false;
		}

		if (effect4)
		{
			Object* tinglingEffect_1 = new TinglingEffect_1;
			tinglingEffect_1->SetSize(200.f, 80.f);
			tinglingEffect_1->Init();
			tinglingEffect_1->SetPos(260.f, _leftHandPos.y);
			tinglingEffect_1->SetAngle(180.f);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_1);

			Object* tinglingEffect_2 = new TinglingEffect_2;
			tinglingEffect_2->SetSize(200.f, 80.f);
			tinglingEffect_2->Init();
			tinglingEffect_2->SetPos(460.f, _leftHandPos.y);
			GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_2);

			effect4 = false;
		}

		float g = 250.f;

		_dir = (destPos - _leftHandPos);
		_dir.Normalize();

		Vector prevPos = _leftHandPos;
		float prevDist = (destPos - prevPos).Length();

		if (prevDist > _dstLength / 2)
		{
			_info._speed += g * deltaTime;

			_leftHandPos += _dir * _info._speed;
		}
		else
		{
			_info._speed -= g * deltaTime;

			_leftHandPos += _dir * _info._speed;
		}

		float nowDist = (destPos - _leftHandPos).Length();

		if (nowDist > prevDist)
		{
			if (effect3)
			{
				Object* elcEffect1_R = new ElectroEffect_1;
				elcEffect1_R->SetPos(_leftHandPos.x, _leftHandPos.y);
				elcEffect1_R->Init();
				elcEffect1_R->SetSize(80.f, 80.f);
				GET_SINGLE(ObjectManager)->Add(EFFECT, elcEffect1_R);

				effect3 = false;
			}
			static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Hit);

			if ((float)_info._hp / (float)_info._maxHp < 0.5)
				GET_SINGLE(Camera)->StartShake(0.3f, Strength::Big);
			else
				GET_SINGLE(Camera)->StartShake(0.2f, Strength::Middle);

			_leftHandPos = destPos;
			_startPos = { _info._pos.x - _handLengthx, _info._pos.y + 35.f };
			_dstLength = (_startPos - _leftHandPos).Length();
			_info._speed = 0.f;
		}

		Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

		if (GET_SINGLE(CollisionManager)->OnlyCheck(player, _leftHand))
		{
			static_cast<Player*>(player)->GetUnHit() = true;
			player->CalcHp(-1);
		}
	}

	if ((float)_info._hp / (float)_info._maxHp < 0.5)
	{
		if (_leftHandPos == destPos && _patternTime1 < 1.4f)
		{
			Pattern5Bullet();
		}
	}


	if (_patternTime1 > 1.4f && _patternTime1 < 1.6f)
	{
		static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Attack);

		if (_patternTime1 < 1.5f)
		{
			_gSpeed += g * deltaTime;
		}
		else
		{
			_gSpeed -= g * deltaTime;
		}
		_info._pos.x += _gSpeed / 2;
		_headPos.x += _gSpeed / 2;
		_rightHandPos.x += _gSpeed / 2;
		_leftHandPos.x += _gSpeed / 2;

		_rightHandPos.x += _gSpeed / 4;
		_rightHandPos.y += _gSpeed / 2;
	}
	if (_patternTime1 > 1.4f && _leftHandPos != _startPos)
	{
		_startPos = { _info._pos.x + _handLengthx, _info._pos.y + 35.f };

		float g = 50.f;

		if ((float)_info._hp / (float)_info._maxHp < 0.5)
			g = 150.f;

		if (_leftHandPos != _startPos)
		{
			_dir = (_startPos - _leftHandPos);
			_dir.Normalize();

			Vector prevPos = _leftHandPos;
			float prevDist = (_startPos - prevPos).Length();

			if (prevDist > _dstLength / 2)
			{
				_info._speed += g * deltaTime;

				_leftHandPos += _dir * _info._speed;
			}
			else
			{
				_info._speed -= g * deltaTime;

				_leftHandPos += _dir * _info._speed;
			}

			float nowDist = (_startPos - _leftHandPos).Length();

			if (nowDist > prevDist)
				_leftHandPos = _startPos;
		}
	}

	if (_patternTime1 > 1.6f && _leftHandPos == _startPos)
	{
		{
			_loc = Location::LB;
			_pattern = BossPattern::None;
			_canPattern = true;
			_patternDelay = 0.f;
			_info._speed = 0.f;

			static_cast<BossHead*>(_Head)->SetHead(Heads::Stand);
			static_cast<LeftHand*>(_leftHand)->SetHands(Hands::Stand);
			static_cast<RightHand*>(_rightHand)->SetHands(Hands::Stand);

			_patternTime1 = 0.f;
			_patternTime2 = 0.f;
			_patternTime3 = 0.f;

			effect1 = true;
			effect2 = true;
			effect3 = true;
			effect4 = true;
			effect5 = true;
			effect6 = true;
			effect7 = true;
			effect8 = true;

			_bulletDelay = 0.f;
			_bulletCnt = 0;
			_gSpeed = 0.f;

			_startPos = {};
			_soundPlay = false;
		}
	}
}

void Boss::SmashHit()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	float g = 1800.f;

	_smashSpeed -= g * deltaTime;

	Vector dir = (_dest - _info._pos);
	dir.Normalize();

	_info._pos += _info._dir * _smashSpeed * deltaTime;

	if (_smashSpeed <= 0.f)
	{
		_info._smashHit = false;
	}
}

void Boss::MoveHead()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();


	if (_headMoveTime > 0.5f || _headMoveTime < 0.f)
	{
		_headDir = (_headDir == true ? false : true);
	}

	if (_headDir)
	{
		_headMoveTime += deltaTime;

		_headPos.x = _info._pos.x;
		_headPos.y = _info._pos.y - 70.f + _partsSpeed * _headMoveTime * 20;
	}
	else if (!_headDir)
	{
		_headMoveTime -= deltaTime;

		_headPos.x = _info._pos.x;
		_headPos.y = _info._pos.y - 70.f + _partsSpeed * _headMoveTime * 20;
	}
}

void Boss::MoveHand()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	if (_handMoveTime > 0.5f || _handMoveTime < 0.f)
	{
		_handDir = (_handDir == true ? false : true);
	}

	if (_handDir)
	{
		_handMoveTime += deltaTime;

		_leftHandPos.x = _info._pos.x - 95.f - _partsSpeed * _handMoveTime * 20;
		_leftHandPos.y = _info._pos.y + 35.f;

		_rightHandPos.x = _info._pos.x + 95.f + _partsSpeed * _handMoveTime * 20;
		_rightHandPos.y = _info._pos.y + 35.f;
	}
	else if (!_handDir)
	{
		_handMoveTime -= deltaTime;

		_leftHandPos.x = _info._pos.x - 95.f - _partsSpeed * _handMoveTime * 20;
		_leftHandPos.y = _info._pos.y + 35.f;

		_rightHandPos.x = _info._pos.x + 95.f + _partsSpeed * _handMoveTime * 20;
		_rightHandPos.y = _info._pos.y + 35.f;
	}
}

void Boss::CreateBullet()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_bulletDelay += deltaTime;

	if (_bulletDelay > 0.1f && _bulletCnt < 3)
	{
		CreateBullet1(30.f);
		CreateBullet1(90.f);
		CreateBullet1(150.f);
		CreateBullet1(210.f);
		CreateBullet1(270.f);
		CreateBullet1(330.f);

		CreateBullet2(0.f);
		CreateBullet2(60.f);
		CreateBullet2(120.f);
		CreateBullet2(180.f);
		CreateBullet2(240.f);
		CreateBullet2(300.f);

		_bulletDelay = 0.f;
		_bulletCnt++;
	}
}

void Boss::CreateBulletOnce()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_bulletDelay += deltaTime;

	if (_bulletDelay > 0.1f && _bulletCnt < 1)
	{
		CreateBullet1(30.f);
		CreateBullet1(90.f);
		CreateBullet1(150.f);
		CreateBullet1(210.f);
		CreateBullet1(270.f);
		CreateBullet1(330.f);

		CreateBullet2(0.f);
		CreateBullet2(60.f);
		CreateBullet2(120.f);
		CreateBullet2(180.f);
		CreateBullet2(240.f);
		CreateBullet2(300.f);

		_bulletDelay = 0.f;
		_bulletCnt++;
	}
}

void Boss::CreateBullet1(float angle)
{
	float degree = angle;
	float rad = degree * PI / 180.0f;

	float dirX = cosf(rad);
	float dirY = sinf(rad);

	Object* bullet1 = new Bullet1();
	bullet1->Init();
	bullet1->SetDir({ dirX , dirY });
	bullet1->SetAngle(angle);
	bullet1->SetSize(30.f, 30.f);
	bullet1->SetSpeed(4.0f);
	bullet1->SetPos(_info._pos.x, _leftHandPos.y);
	GET_SINGLE(ObjectManager)->Add(MONSTER_PROJECTILE, bullet1);
}

void Boss::CreateBullet2(float angle)
{
	float degree = angle;
	float rad = degree * PI / 180.0f;

	float dirX = cosf(rad);
	float dirY = sinf(rad);

	Object* bullet2 = new Bullet2();
	bullet2->Init();
	bullet2->SetDir({ dirX , dirY });
	bullet2->SetAngle(angle);
	bullet2->SetSize(30.f, 30.f);
	bullet2->SetSpeed(4.0f);
	bullet2->SetPos(_info._pos.x, _leftHandPos.y);
	GET_SINGLE(ObjectManager)->Add(MONSTER_PROJECTILE, bullet2);
}

void Boss::CreateBullet2_R(float angle)
{
	float degree = angle;
	float rad = degree * PI / 180.0f;

	float dirX = cosf(rad);
	float dirY = sinf(rad);

	Object* bullet2 = new Bullet2();
	bullet2->Init();
	bullet2->SetDir({ dirX , dirY });
	bullet2->SetAngle(angle);
	bullet2->SetSize(30.f, 30.f);
	bullet2->SetSpeed(5.0f);
	bullet2->SetPos(_rightHandPos.x, _rightHandPos.y);
	GET_SINGLE(ObjectManager)->Add(MONSTER_PROJECTILE, bullet2);
}

void Boss::CreateBullet2_L(float angle)
{
	float degree = angle;
	float rad = degree * PI / 180.0f;

	float dirX = cosf(rad);
	float dirY = sinf(rad);

	Object* bullet2 = new Bullet2();
	bullet2->Init();
	bullet2->SetDir({ dirX , dirY });
	bullet2->SetAngle(angle);
	bullet2->SetSize(30.f, 30.f);
	bullet2->SetSpeed(5.0f);
	bullet2->SetPos(_leftHandPos.x, _leftHandPos.y);
	GET_SINGLE(ObjectManager)->Add(MONSTER_PROJECTILE, bullet2);
}

void Boss::Pattern4Bullet()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_bulletDelay += deltaTime;

	if (_bulletDelay > 0.1f && _bulletCnt < 3)
	{
		CreateBullet2_R(0.f);
		CreateBullet2_R(30.f);
		CreateBullet2_R(60.f);
		CreateBullet2_R(90.f);
		CreateBullet2_R(330.f);
		CreateBullet2_R(300.f);
		CreateBullet2_R(270.f);

		_bulletDelay = 0.f;
		_bulletCnt++;
	}
}

void Boss::Pattern5Bullet()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_bulletDelay += deltaTime;

	if (_bulletDelay > 0.1f && _bulletCnt < 3)
	{
		CreateBullet2_L(90.f);
		CreateBullet2_L(120.f);
		CreateBullet2_L(150.f);
		CreateBullet2_L(180.f);
		CreateBullet2_L(210.f);
		CreateBullet2_L(240.f);
		CreateBullet2_L(270.f);

		_bulletDelay = 0.f;
		_bulletCnt++;
	}
}

void Boss::DeadEffect()
{
	Object* bossDead = new BossDead;
	bossDead->SetPos(_info._pos.x - 80.f, _leftHandPos.y- 100.f);
	bossDead->Init();
	GET_SINGLE(ObjectManager)->Add(EFFECT, bossDead);

	bossDead = new BossDead;
	bossDead->SetPos(_info._pos.x + 70.f, _leftHandPos.y - 80.f);
	bossDead->Init();
	GET_SINGLE(ObjectManager)->Add(EFFECT, bossDead);

	bossDead = new BossDead;
	bossDead->SetPos(_info._pos.x + 50.f, _leftHandPos.y + 100.f);
	bossDead->Init();
	GET_SINGLE(ObjectManager)->Add(EFFECT, bossDead);

	bossDead = new BossDead;
	bossDead->SetPos(_info._pos.x - 80.f, _leftHandPos.y + 80.f);
	bossDead->Init();
	GET_SINGLE(ObjectManager)->Add(EFFECT, bossDead);

	Object* blackOutEffect = new BlackOutEffect;
	blackOutEffect->Init();
	blackOutEffect->SetPos(WINCX / 2, WINCY / 2);
	GET_SINGLE(ObjectManager)->Add(EFFECT, blackOutEffect);

	Object* bigCrashEffect = new BigCrashEffect;
	bigCrashEffect->Init();
	bigCrashEffect->SetPos(_info._pos.x, _leftHandPos.y);
	GET_SINGLE(ObjectManager)->Add(EFFECT, bigCrashEffect);

	Object* tinglingEffect_1 = new TinglingEffect_1;
	tinglingEffect_1->SetSize(360.f, 140.f);
	tinglingEffect_1->Init();
	tinglingEffect_1->SetPos(_info._pos.x - 200.f, _leftHandPos.y);
	tinglingEffect_1->SetAngle(180.f);
	GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_1);

	Object* tinglingEffect_2 = new TinglingEffect_2;
	tinglingEffect_2->SetSize(360.f, 140.f);
	tinglingEffect_2->Init();
	tinglingEffect_2->SetPos(_info._pos.x + 200.f, _leftHandPos.y);
	GET_SINGLE(ObjectManager)->Add(EFFECT, tinglingEffect_2);
}
