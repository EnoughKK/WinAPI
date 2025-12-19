#include "pch.h"
#include "Pet.h"
#include "Player.h"
#include "Rifle_bullet.h"
#include "Shotgun_Bullet.h"

Pet::Pet()
{
}

Pet::~Pet()
{
}

void Pet::Init()
{
	Object* player = GET_SINGLE(ObjectManager)->GetPlayer();
	Vector playerPos = player->GetPos();
	Vector playerDir = player->GetDir();

	if (playerDir.x > 0)
		_info._pos = { playerPos.x + 10.f, playerPos.y - 30.f };
	else
		_info._pos = { playerPos.x - 10.f, playerPos.y - 30.f };

	_info._size = { 40.f,40.f };
	_info._flipX = false;
	_info._angle = 0.f;
	_info._speed = 2.3f;
	_gunType = GunType::Rifle;

	CreateSprite();

	_sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Pet_1");
}

int Pet::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();


	Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetPlayer());
	Vector playerPos = player->GetPos();
	Vector playerDir = player->GetDir();

	Vector targetPos;

	if (playerDir.x > 0)
	{
		targetPos = { playerPos.x + 10.f, playerPos.y - 30.f };
		_info._flipX = false;
	}
	else
	{
		targetPos = { playerPos.x - 10.f, playerPos.y - 30.f };
		_info._flipX = true;
	}
		
	float followSpeed = 8.f;
	_info._pos += (targetPos - _info._pos) * followSpeed * deltaTime;

	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::RightMouse)
		&& player->GetBulletCnt() > 0)
	{
		switch (_gunType)
		{
		case GunType::Rifle:
			Rifle();
			break;
		case GunType::ShotGun:
			ShotGun();
			break;
		}

		player->GetBulletCnt() -= 1;
	}

	return OBJ_NOEVENT;
}

void Pet::Late_Update()
{
}

void Pet::Render(ID2D1HwndRenderTarget* _renderTarget)
{


	Super::Render(_renderTarget);
}

void Pet::Release()
{
}

void Pet::CreateSprite()
{
	Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

	GET_SINGLE(ResourceManager)->CreateSprite(L"Pet_1", tex, 1376, 368, 16, 16);
}

void Pet::Rifle()
{
	POINT TempMousePos = GET_SINGLE(InputManager)->GetMousePos();
	Vector MousePos = { (float)TempMousePos.x, (float)TempMousePos.y };

	float attckAngle = atan2((MousePos.y - _info._pos.y), (MousePos.x - _info._pos.x)) * 180.f / PI;
	Vector dir = { (MousePos.x - _info._pos.x), (MousePos.y - _info._pos.y) };
	dir.Normalize();

	Object* rifle = new Rifle_bullet;
	rifle->SetPos(_info._pos.x, _info._pos.y);
	rifle->SetDir(dir);
	rifle->SetAngle(attckAngle);
	rifle->Init();
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, rifle);

	GET_SINGLE(SoundManager)->Play(L"glock");
}

void Pet::ShotGun()
{
	GET_SINGLE(SoundManager)->Play(L"shotgun");

	POINT TempMousePos = GET_SINGLE(InputManager)->GetMousePos();
	Vector MousePos = { (float)TempMousePos.x, (float)TempMousePos.y };

	float attckAngle = atan2((MousePos.y - _info._pos.y), (MousePos.x - _info._pos.x)) * 180.f / PI;
	Vector dir = { (MousePos.x - _info._pos.x), (MousePos.y - _info._pos.y) };
	dir.Normalize();

	Object* shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(dir);
	shotgun1->SetAngle(attckAngle);
	shotgun1->Init();
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	float rad = (attckAngle - 10.f) * PI / 180.f;

	Vector finalDir;
	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle - 10.f);
	shotgun1->Init();
	shotgun1->SetSpeed(9.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle - 5.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle - 5.f);
	shotgun1->Init();
	shotgun1->SetSpeed(11.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle + 3.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle + 3.f);
	shotgun1->Init();
	shotgun1->SetSpeed(10.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle + 5.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle + 5.f);
	shotgun1->Init();
	shotgun1->SetSpeed(9.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle + 7.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle + 7.f);
	shotgun1->Init();
	shotgun1->SetSpeed(10.5f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);


	rad = (attckAngle - 2.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle - 2.f);
	shotgun1->Init();
	shotgun1->SetSpeed(9.5f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle - 10.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle - 10.f);
	shotgun1->Init();
	shotgun1->SetSpeed(5.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle + 10.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle + 10.f);
	shotgun1->Init();
	shotgun1->SetSpeed(7.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle + 2.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle + 2.f);
	shotgun1->Init();
	shotgun1->SetSpeed(13.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle + 15.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle + 15.f);
	shotgun1->Init();
	shotgun1->SetSpeed(10.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle - 15.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle - 15.f);
	shotgun1->Init();
	shotgun1->SetSpeed(11.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

	rad = (attckAngle - 13.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle - 13.f);
	shotgun1->Init();
	shotgun1->SetSpeed(13.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);


	rad = (attckAngle + 11.f) * PI / 180.f;

	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	shotgun1 = new Shotgun_Bullet;
	shotgun1->SetPos(_info._pos.x, _info._pos.y);
	shotgun1->SetDir(finalDir);
	shotgun1->SetAngle(attckAngle + 11.f);
	shotgun1->Init();
	shotgun1->SetSpeed(10.f);
	GET_SINGLE(ObjectManager)->Add(PLAYER_PROJECTILE, shotgun1);

}
