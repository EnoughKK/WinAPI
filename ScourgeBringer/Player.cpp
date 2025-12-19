#include "pch.h"
#include "Player.h"
#include "IdleSwordAtk_1.h"
#include "Tilemap.h"
#include "TilemapObject.h"
#include "SmashEffect.h"
#include "StageBoss.h"
#include "Pet.h"
#include "DashAttack.h"
#include "Player_Hit.h"
#include "Hit_Orange.h"
#include "Player_Sumon.h"
#include "Floor.h"
#include "Potal.h"
#include "Special_Effect.h"
#include "Special_Line.h"
#include "GetSP_Effect.h"

Player::Player()
{
}

Player::~Player()
{
	Release();
}

void Player::Init()
{
	_info._pos = { WINCX/2, WINCY/2 };
	_info._size = { 40.f,40.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 3.0f;
	_info._atk = 1.0f;
	_info._maxHp = 10.f;
	_info._hp = 10.f;
	_info._blood = 650.f;
	_info._dir = { 1.f, 0.f };
	_powerUp = 50;
	_bulletCnt = 6;

	SetFlipbook();

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Idle");

	_runSumTime = 0.f;
	_jumpSumTime = 0.f;
	_jumpSpeed = 0.f;
	_jumpCnt = 0;

	//GetSpecial();
}

int Player::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	if (_SpecialAtk)
	{
		_specialTime += deltaTime;
		_specialDelay += deltaTime;



		if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
		{
			Object* boss = GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front();

			if (!_targetEffect)
			{
				GET_SINGLE(Camera)->StartShake(1.5f, Strength::Middle);
				GET_SINGLE(SceneManager)->SpecialStop(1.5f);
				GET_SINGLE(ObjectManager)->SetSPR(true, 0.f);
				_targetEffect = true;
			}

			if (_specialDelay > 0.1f)
			{
				GET_SINGLE(SoundManager)->Play(L"Dash2");

				boss->CalcHp(-2.f);

				if (boss->GetHp() <= 0)
					boss->SetHp(0);

				_specialDelay = 0.f;

				Object* special_Effect = new Special_Effect;
				special_Effect->SetPos(boss->GetPos().x, boss->GetPos().y);
				special_Effect->Init();
				GET_SINGLE(ObjectManager)->Add(SPECIAL_EFFECT, special_Effect);

				Object* special_Line = new Special_Line;
				special_Line->SetPos(boss->GetPos().x, boss->GetPos().y);
				special_Line->Init();
				GET_SINGLE(ObjectManager)->Add(SPECIAL_EFFECT, special_Line);
			}
		}

		// 초기화
		if (_specialTime > 1.5f)
		{
			_specialDelay = 0.2f;
			_specialTime = 0.f;
			_SpecialAtk = false;
			_targetEffect = false;

			_canSpecial = false;
			GET_SINGLE(ObjectManager)->Remove(SPECIAL_EFFECT, _SE);
		}

		return OBJ_NOEVENT;
	}

	_info._prevPos = _info._pos;
	_isSlide = false;

	if (_info._blood > 999)
		_info._blood = 999;

	if (_isSumon)
	{
		if (_sumonDelay == 0.f)
		{
			GET_SINGLE(Camera)->StartShake(0.4f, Strength::Weak);
			GET_SINGLE(SoundManager)->Play(L"PlayerSumon");
		}
			

		_sumonDelay += deltaTime;

		if (_sumonDelay > 0.9)
		{
			_isSumon = false;
			_sumonDelay = 0.f;
		}
	}

	if (_isDownJump)
	{
		_DownJumpColDelay += deltaTime;

		if (_DownJumpColDelay > 2.0)
		{
			_isDownJump = false;
			_DownJumpColDelay = 0.f;
		}
	}
	
	

	if (_pet == nullptr)
	{
		_pet = new Pet;
		_pet->Init();
		GET_SINGLE(ObjectManager)->Add(PET, _pet);
	}
	if (_bulletCnt < 0)
		_bulletCnt = 0;

	

	_info._finalAtk = _info._atk + (_info._atk * _powerUp * 0.01);

	float g = 7.f;		// 중력가속도
	_info._speed = 3.0f;
	_jumpSumTime += deltaTime;
	_runSumTime += deltaTime;

	_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Idle");

	if (_unHit)
	{
		_unHitDelay += deltaTime;

		if (!_hitEffect)
		{
			Object* player_Hit = new Player_Hit;
			player_Hit->SetPos(_info._pos.x, _info._pos.y);
			player_Hit->Init();
			GET_SINGLE(ObjectManager)->Add(EFFECT, player_Hit);

			Object* hit_Orange = new Hit_Orange;
			hit_Orange->Init();
			GET_SINGLE(ObjectManager)->Add(EFFECT, hit_Orange);

			GET_SINGLE(Camera)->StartShake(0.4f, Strength::Middle);

			_hitEffect = true;
		}

		if (_unHitDelay > 1.5)
		{
			_unHit = false;
			_unHitDelay = 0.f;
			_hitEffect = false;
		}
	}

	// 슬라이드시
	//if (_isSlide)
	//{
	//	float g = 2.f;

	//	InitJump();

	//	if (_isRightWall)
	//	{
	//		if (_isSlideRun)
	//		{
	//			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Run");
	//			_info._angle = 90.f;
	//		}	
	//		else
	//		{
	//			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Slide");
	//			_info._flipX = true;
	//			_info._angle = 0.f;
	//		}
	//	}
	//	else
	//	{
	//		if (_isSlideRun)
	//		{
	//			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Run");
	//			_info._angle = -90.f;
	//		}
	//		else
	//		{
	//			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Slide");
	//			_info._flipX = false;
	//			_info._angle = 0.f;
	//		}
	//		
	//	}	

	//	if (_slideStart)
	//	{
	//		_slideSpeed = 0.f;
	//		_slideStart = false;
	//	}

	//	_slideSpeed -= g * deltaTime;

	//	_info._pos.y -= _slideSpeed;
	//}
	//else
	//{
	//	if (!_slideStart)
	//	{
	//		if (_isRightWall)
	//			_info._pos.x += _info._speed;
	//		else
	//			_info._pos.x -= _info._speed;
	//	}


	//	_info._angle = 0.f;
	//	_slideSpeed = 0.f;
	//	_slideStart = true;
	//}

	// 중력
	if (_jumpSumTime > 0.005f && !_isSlide)
	{
		_jumpSumTime = 0;

		_jumpSpeed -= g * deltaTime;

		// 일반공격시
		if (_isSwordAttack && _jumpSpeed < 0.f)
		{
			_jumpSpeed = -0.3f;
		}

		if ((_isDash && _dashDelay < _dashTime) || _isSmash)
		{
			_jumpSpeed = 0.f;
		}

		_info._pos.y -= _jumpSpeed;
	}

	// 대시
	if (_isDash)
	{
		_dashDelay += deltaTime;

		_dashSpeed -= g * deltaTime;

		if(_dashDelay < _dashTime)
			_info._pos += _dashDir * _dashSpeed * deltaTime * 100;

		if (_dashDelay > 0.3)
			_isDash = false;
	}

	// 스매시
	if (_isSmash)
	{
		_smashDelay += deltaTime;

		if (_smashDelay > 0.2 && !_isSmashEffect)
		{
			float effectAngle = atan2(_dashDir.y, _dashDir.x) * 180.f / PI;

			Object* smashEffect = new SmashEffect;
			smashEffect->SetAngle(effectAngle);
			smashEffect->SetPos(_info._pos.x + _dashDir.x * 20, _info._pos.y + _dashDir.y * 20);
			smashEffect->Init();
			GET_SINGLE(ObjectManager)->Add(PLAYER_SMASH, smashEffect);
			_isSmashEffect = true;
		}

		if (_smashDelay > 0.2 && _smashDelay < 0.215)
		{
			_info._pos += _dashDir * (_dashSpeed);
		}

		if (_smashDelay < 0.2)
		{
			GET_SINGLE(Camera)->StartShake(0.2f, Strength::Middle);
		}

		if (_smashDelay > 0.4)
		{
			_isSmash = false;
			_isSmashEffect = false;
		}
	}

	if (!GET_SINGLE(ObjectManager)->GetObjectList(LineCol)->empty())
	{
		static_cast<Floor*>(GET_SINGLE(ObjectManager)->GetObjectList(LineCol)->front())->DoorCollision();
	}
	TileCollsion();
	MonsterCollision();

	// 일반공격시
	if (_isSwordAttack)
	{
		if (_jumpSpeed < 0.f)
			_info._speed = 1.0f;
	}

	if (!(_isDash && _dashDelay < _dashTime) && !_isSmash)
		Key_Input();

	ChooseFlipbook();

	if (_runSumTime > 0.005f)
	{
		_runSumTime = 0.f;
	}

	EffectUpdate();

	Super::Flipbook_Update();
	Object::Update_Rect();

	if (_info._hp <= 0)
		_info._hp = 0;

	return OBJ_NOEVENT;
}

void Player::Late_Update()
{

}

void Player::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	if (_unHit)
	{
		_unHitEffectDelay += deltaTime;

		if (_unHitEffectDelay > 0.1)
		{
			_info._blend = (_info._blend == 1.0f ? 0.1f : 1.0f);
		}
	}
	else
		_info._blend = 1.0f;

	Potal* potal = nullptr;

	if (!GET_SINGLE(ObjectManager)->GetObjectList(POTAL)->empty())
		potal = static_cast<Potal*>(GET_SINGLE(ObjectManager)->GetObjectList(POTAL)->front());

	if (!_isSumon || (_isSumon && _sumonDelay > 0.6f))
	{
		if (potal != nullptr && potal->GetEffectStart())
		{
			GET_SINGLE(ObjectManager)->GetObjectList(PET)->front()->SetBlend(0.f);
		}
		else
		{
			GET_SINGLE(ObjectManager)->GetObjectList(PET)->front()->SetBlend(1.f);
			Super::Render(_renderTarget);
		}
			
	}
		
}

void Player::Release()
{

}

void Player::Key_Input()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	POINT TempMousePos = GET_SINGLE(InputManager)->GetMousePos();
	Vector MousePos = { (float)TempMousePos.x, (float)TempMousePos.y };

	Vector& pos = _info._pos;
	float speed = _info._speed;

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::R) && _canSpecial)
	{
		_SpecialAtk = true;
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::A) && _jumpSpeed == 0)
	{
		GET_SINGLE(SoundManager)->Play(L"Run");
	}
	if (GET_SINGLE(InputManager)->GetButton(KeyType::A) && !_isSlide)
	{
		if (_isSlide && !_isRightWall)
			_isSlide = false;

		_info._dir = { -1.f, 0.f };

		_info._flipX = true;

		if (_runSumTime > 0.005f)
		{
			pos.x -= speed;
		}

		if (_jumpSpeed == 0.f)
		{
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Run");
			if (_idx > _flipbook->GetInfo().end)
				_idx = 0;	
		}
	}
	if (GET_SINGLE(InputManager)->GetButtonUp(KeyType::A))
	{
		GET_SINGLE(SoundManager)->Stop(L"Run");
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::D) && _jumpSpeed == 0)
	{
		GET_SINGLE(SoundManager)->Play(L"Run");
	}
	if (GET_SINGLE(InputManager)->GetButton(KeyType::D) && !_isSlide)
	{
		if (_isSlide && _isRightWall)
			_isSlide = false;

		_info._dir = { 1.f, 0.f };
		_info._flipX = false;

		if (_runSumTime > 0.005f)
		{
			pos.x += speed;
		}

		if (_jumpSpeed == 0.f)
		{
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Run");
			if (_idx > _flipbook->GetInfo().end)
				_idx = 0;
		}
	}
	if (GET_SINGLE(InputManager)->GetButtonUp(KeyType::D))
	{
		GET_SINGLE(SoundManager)->Stop(L"Run");
	}

	if (GET_SINGLE(InputManager)->GetButton(KeyType::S))
	{
		if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::SpaceBar))
		{
			if (!_isDownJump && _jumpSpeed == 0.f)
			{
				_jumpCnt = 2;
				_isDownJump = true;
				_jumpSpeed = 0.f;
			}
		}
	}

	//if (GET_SINGLE(InputManager)->GetButton(KeyType::W))
	//{
	//	if (_isSlide)
	//	{
	//		_isSlideRun = true;
	//		_slideSpeed = 3.0f;
	//	}
	//}
	//if (GET_SINGLE(InputManager)->GetButtonUp(KeyType::W))
	//{
	//	_isSlideRun = false;
	//	_slideSpeed = 0.f;
	//}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::SpaceBar))
	{
		if (_isSlide)
			_isSlide = false;

		if (_jumpCnt == 0)
			GET_SINGLE(SoundManager)->Play(L"Jump");
		else if (_jumpCnt == 1)
			GET_SINGLE(SoundManager)->Play(L"DoubleJump");

		if (_jumpCnt < 2 && !_isDownJump)
		{
			_jumpSpeed = 4.f;
			_jumpSumTime = 0.f;

			_jumpCnt++;

		}


	}
	if (GET_SINGLE(InputManager)->GetButton(KeyType::SpaceBar))
	{

	}
	if (GET_SINGLE(InputManager)->GetButtonUp(KeyType::SpaceBar))
	{
		if (_jumpSpeed > 0 && !_isDownJump)
			_jumpSpeed = 0.f;
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::LeftMouse))
	{
		_isSwordAttack = true;
		_swordAttackDelay = 0.f;
		_swordAttackDir = { (MousePos.x - pos.x), (MousePos.y - pos.y) };
		_swordAttackDir.Normalize();
		_swordAttackDir *= 10.f;

		float attckAngle = atan2((MousePos.y - pos.y), (MousePos.x - pos.x)) * 180.f / PI;

		Object* _swordEffect = new IdleSwordAtk_1;
		_swordEffect->SetAngle(attckAngle);
		_swordEffect->SetPos(pos.x + _swordAttackDir.x, pos.y + _swordAttackDir.y + 5.f);
		_swordEffect->Init();
		GET_SINGLE(ObjectManager)->Add(PLAYER_ATTACK, _swordEffect);

		switch (_attackCnt % 3)
		{
		case 0:
			GET_SINGLE(SoundManager)->Play(L"Attack1");
			break;
		case 1:
			GET_SINGLE(SoundManager)->Play(L"Attack2");
			break;
		case 2:
			GET_SINGLE(SoundManager)->Play(L"Attack3");
			break;
		}

		_attackCnt++;
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::LShift))
	{
		if (!_isDash)
		{
			_isDash = true;
			_dashDelay = 0.f;
			_dashSpeed = 20.f;

			_isSwordAttack = true;
			_swordAttackDelay = 0.f;
			_swordAttackDir = { (MousePos.x - pos.x), (MousePos.y - pos.y) };
			_swordAttackDir.Normalize();
			_dashDir = _swordAttackDir;

			_swordAttackDir *= 10.f;

			float attckAngle = atan2((MousePos.y - pos.y), (MousePos.x - pos.x)) * 180.f / PI;

			Object* _swordEffect = new DashAttack;
			_swordEffect->SetAngle(attckAngle);
			_swordEffect->Init();
			_swordEffect->SetPos(pos.x + _swordAttackDir.x, pos.y + _swordAttackDir.y + 5.f);
			GET_SINGLE(ObjectManager)->Add(PLAYER_ATTACK, _swordEffect);

			switch (_dashCnt % 2)
			{
			case 0:
				GET_SINGLE(SoundManager)->Play(L"Dash1");
				break;
			case 1:
				GET_SINGLE(SoundManager)->Play(L"Dash2");
				break;
			}

			_dashCnt++;
		}
	}

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::E))
	{
		switch (_smashCnt % 2)
		{
		case 0:
			GET_SINGLE(SoundManager)->Play(L"Smash3");
			break;
		case 1:
			GET_SINGLE(SoundManager)->Play(L"Smash4");
			break;
		}
		_smashCnt++;

		_idx = 0;
		_isSmash = true;
		_smashDelay = 0;

		_dashDir = { (MousePos.x - pos.x), (MousePos.y - pos.y) };
		_dashDir.Normalize();

		if(_dashDir.x > 0)
			_info._flipX = false;
		else
			_info._flipX = true;
	}
}

void Player::ChooseFlipbook()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	if (_jumpSpeed > 0)
	{
		if (_jumpCnt < 2)
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_JumpUp");
		else
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_DoubleJump");
	}
	else if (_jumpSpeed < 0)
	{
		if (_jumpCnt < 2)
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_JumpDown");
		else
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_DoubleJump");
	}

	if (_isSwordAttack)
	{
		_swordAttackDelay += deltaTime;

		if (_swordAttackDelay > 0.4f)
		{
			_isSwordAttack = false;
			_swordAttackDelay = 0.f;
		}

		if (_jumpSpeed != 0)
		{
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_JumpSowrdAttack");
		}
		else if (GET_SINGLE(InputManager)->GetButton(KeyType::A) || GET_SINGLE(InputManager)->GetButton(KeyType::D))
		{
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_RunSowrdAttack");
		}
		else
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_SowrdAttack");

	}

	if (_isSmash)
	{
		if(_dashDir.y < 0)
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Smash");
		else
			_flipbook = GET_SINGLE(ResourceManager)->GetFlipbook(L"Player_Smash2");
	}


	if (_idx > _flipbook->GetInfo().end)
		_idx = 0;
}

void Player::EffectUpdate()
{
	// 이펙트 위치 조정
	if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER_ATTACK)->empty())
	{
		const vector<Object*>* atkList = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER_ATTACK);

		for (Object* atk : *atkList)
		{
			atk->SetPos(_info._pos.x + _swordAttackDir.x, _info._pos.y + _swordAttackDir.y + 5.f);
		}
	}

	// 이펙트 위치 조정
	if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER_SMASH)->empty())
	{
		const vector<Object*>* atkList = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER_SMASH);

		for (Object* atk : *atkList)
		{
			atk->SetPos(_info._pos.x + _dashDir.x * 20, _info._pos.y + _dashDir.y * 20);
		}
	}
}

void Player::TileCollsion()
{
	//Tilemap* tilemap = static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->GetTilemap();

	static_cast<TilemapObject*>(GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front())->TileCollision_Player();

}

void Player::MonsterCollision()
{
	const vector<Object*>* pjtList = GET_SINGLE(ObjectManager)->GetObjectList(MONSTER_PROJECTILE);

	for (auto pjt : (*pjtList))
	{
		if (GET_SINGLE(CollisionManager)->OnlyCheck(this, pjt))
		{
			if (!_unHit)
			{
				_info._hp--;
				_unHit = true;
				GET_SINGLE(SceneManager)->Stop(0.2f);
				//GET_SINGLE(Camera)->StartShake(0.2f, Strength::Middle);

			}

			pjt->SetHp(0);
		}
	}
}

void Player::InitJump()
{
	_jumpSpeed = 0.f;
	_jumpCnt = 0;
}

void Player::Sumon()
{
	_isSumon = true;

	Object* player_Sumon = new Player_Sumon;
	player_Sumon->SetPos(_info._pos.x, _info._pos.y - 280.f);
	player_Sumon->Init();
	GET_SINGLE(ObjectManager)->Add(EFFECT, player_Sumon);
}

void Player::GetSpecial()
{
	_canSpecial = true;

	Object* getSP_Effect = new GetSP_Effect;
	getSP_Effect->SetPos(WINCX - 100.f, WINCY - 200.f);
	getSP_Effect->Init();
	GET_SINGLE(ObjectManager)->Add(SPECIAL_EFFECT, getSP_Effect);

	_SE = new Special_Energy;
	_SE->SetPos(WINCX - 100.f, WINCY - 180.f);
	_SE->Init();
	GET_SINGLE(ObjectManager)->Add(SPECIAL_EFFECT, _SE);
}

void Player::SetFlipbook()
{
	GET_SINGLE(ResourceManager)->LoadTexture(L"Common_0", L"Sprite\\Common\\common_0.png");
	IdleFlipbook();
	RunFlipbook();
	JumpUpFlipbook();
	JumpDownFlipbook();
	DoubleJumpFlipbook();
	SwordAttackFlipbook();
	JumpSwordAttackFlipbook();
	RunSwordAttackFlipbook();
	SmashFlipbook();
	SmashFlipbook2();
	SlideFlipbook();
}

void Player::IdleFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	// 서있기
	FlipBook* _idle = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_Idle", _idle);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerIdle_1", tex, 0, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerIdle_2", tex, 32, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerIdle_3", tex, 64, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerIdle_4", tex, 96, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerIdle_5", tex, 128, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerIdle_6", tex, 160, 0, 32, 32);

	info.duration = 0.6f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 5;
	info.loop = true;

	_idle->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerIdle_1");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerIdle_2");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerIdle_3");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerIdle_4");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerIdle_5");
	_idle->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerIdle_6");
	_idle->AddSprite(sp);
}
void Player::RunFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	// 서있기
	FlipBook* _run = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_Run", _run);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRun_1", tex, 192, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRun_2", tex, 224, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRun_3", tex, 256, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRun_4", tex, 288, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRun_5", tex, 320, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRun_6", tex, 352, 0, 32, 32);

	info.duration = 0.6f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 5;
	info.loop = true;

	_run->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRun_1");
	_run->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRun_2");
	_run->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRun_3");
	_run->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRun_4");
	_run->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRun_5");
	_run->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRun_6");
	_run->AddSprite(sp);
}
void Player::JumpUpFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	
	FlipBook* _jumpUp = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_JumpUp", _jumpUp);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerJumpUP_1", tex, 992, 0, 32, 32);


	info.duration = 0.2f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 0;
	info.loop = false;

	_jumpUp->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerJumpUP_1");
	_jumpUp->AddSprite(sp);
}
void Player::JumpDownFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	// 서있기
	FlipBook* _jumpDown = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_JumpDown", _jumpDown);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerJumpDown_1", tex, 1024, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerJumpDown_2", tex, 1056, 0, 32, 32);


	info.duration = 0.2f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 1;
	info.loop = false;

	_jumpDown->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerJumpDown_1");
	_jumpDown->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerJumpDown_2");
	_jumpDown->AddSprite(sp);
}
void Player::DoubleJumpFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	// 서있기
	FlipBook* _doubleJump = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_DoubleJump", _doubleJump);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerDoublejump_1", tex, 480, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerDoublejump_2", tex, 512, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerDoublejump_3", tex, 544, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerDoublejump_4", tex, 576, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerDoublejump_5", tex, 608, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerDoublejump_6", tex, 640, 0, 32, 32);

	info.duration = 0.3f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 5;
	info.loop = true;

	_doubleJump->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerDoublejump_1");
	_doubleJump->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerDoublejump_2");
	_doubleJump->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerDoublejump_3");
	_doubleJump->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerDoublejump_4");
	_doubleJump->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerDoublejump_5");
	_doubleJump->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerDoublejump_6");
	_doubleJump->AddSprite(sp);
}
void Player::SwordAttackFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	// 서있기
	FlipBook* _fb = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_SowrdAttack", _fb);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSowrdAttack_1", tex, 128, 400, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSowrdAttack_2", tex, 160, 400, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSowrdAttack_3", tex, 192, 400, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSowrdAttack_4", tex, 224, 400, 32, 32);

	info.duration = 0.4f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 3;
	info.loop = true;

	_fb->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSowrdAttack_1");
	_fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSowrdAttack_2");
	_fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSowrdAttack_3");
	_fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSowrdAttack_4");
	_fb->AddSprite(sp);
}
void Player::JumpSwordAttackFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	// 서있기
	FlipBook* _JumpSwordAttack = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_JumpSowrdAttack", _JumpSwordAttack);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerJumpSowrdAttack_1", tex, 0, 400, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerJumpSowrdAttack_2", tex, 32, 400, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerJumpSowrdAttack_3", tex, 64, 400, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerJumpSowrdAttack_4", tex, 96, 400, 32, 32);

	info.duration = 0.4f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 3;
	info.loop = true;

	_JumpSwordAttack->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerJumpSowrdAttack_1");
	_JumpSwordAttack->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerJumpSowrdAttack_2");
	_JumpSwordAttack->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerJumpSowrdAttack_3");
	_JumpSwordAttack->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerJumpSowrdAttack_4");
	_JumpSwordAttack->AddSprite(sp);
}
void Player::RunSwordAttackFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	// 서있기
	FlipBook* _RunSwordAttack = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_RunSowrdAttack", _RunSwordAttack);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRunSowrdAttack_1", tex, 256, 400, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRunSowrdAttack_2", tex, 288, 400, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRunSowrdAttack_3", tex, 320, 400, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerRunSowrdAttack_4", tex, 352, 400, 32, 32);

	info.duration = 0.4f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 3;
	info.loop = true;

	_RunSwordAttack->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRunSowrdAttack_1");
	_RunSwordAttack->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRunSowrdAttack_2");
	_RunSwordAttack->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRunSowrdAttack_3");
	_RunSwordAttack->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerRunSowrdAttack_4");
	_RunSwordAttack->AddSprite(sp);
}
void Player::SmashFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	FlipBook* fb = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_Smash", fb);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSmash_1", tex, 1628, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSmash_2", tex, 1660, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSmash_3", tex, 1692, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSmash_4", tex, 1724, 0, 32, 32);

	info.duration = 0.4f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 3;
	info.loop = true;

	fb->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSmash_1");
	fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSmash_2");
	fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSmash_3");
	fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSmash_4");
	fb->AddSprite(sp);
}
void Player::SmashFlipbook2()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	FlipBook* fb = new FlipBook;

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_Smash2", fb);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSmash2_1", tex, 1756, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSmash2_2", tex, 1788, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSmash2_3", tex, 1820, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSmash2_4", tex, 1852, 0, 32, 32);

	info.duration = 0.4f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 3;
	info.loop = true;

	fb->SetInfo(info);


	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSmash2_1");
	fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSmash2_2");
	fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSmash2_3");
	fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSmash2_4");
	fb->AddSprite(sp);
}

void Player::SlideFlipbook()
{
	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	FlipBook* fb = new FlipBook;

	info.duration = 0.2f;
	info.size = { 80, 80 };
	info.start = 0;
	info.end = 1;
	info.loop = false;

	fb->SetInfo(info);

	GET_SINGLE(ResourceManager)->AddFlipbook(L"Player_Slide", fb);

	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSlide_1", tex, 1888, 0, 32, 32);
	GET_SINGLE(ResourceManager)->CreateSprite(L"PlayerSlide_2", tex, 1920, 0, 32, 32);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSlide_1");
	fb->AddSprite(sp);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"PlayerSlide_2");
	fb->AddSprite(sp);
}

