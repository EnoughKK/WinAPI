#include "pch.h"
#include "Floor.h"
#include "Player.h"

Floor::Floor()
{
}

Floor::~Floor()
{
}

void Floor::Init()
{
	_info._pos = {WINCX - 380.f, WINCY - 110.f};
	_info._size = { 320.f,60.f };
}

int Floor::Update()
{
	//DoorCollision();

	return OBJ_NOEVENT;
}

void Floor::Late_Update()
{
}

void Floor::Render(ID2D1HwndRenderTarget* _renderTarget)
{
}

void Floor::Release()
{
}

void Floor::DoorCollision()
{
	Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetPlayer());

	if (GET_SINGLE(CollisionManager)->CollisionLine(player, _info._pos, _info._size, player->GetDownJump()))
	{
		if (player->GetJumpSpeed() < 0.f)
			player->InitJump();

		player->SetDownJump(false);
	}
}
