#include "pch.h"
#include "Special_Line.h"
#include <ctime>
#include <random>

Special_Line::Special_Line()
{
}

Special_Line::~Special_Line()
{
    Safe_Delete(_flipbook);
}

void Special_Line::Init()
{
	std::random_device rd;
	std::mt19937 gen(rd());
	std::uniform_real_distribution<float> dis(0.f, 180.f);

	_finalAngle = dis(gen);
	_dir = (int)dis(gen) % 2;

	_flipbook = new FlipBook;

	_info._angle = _finalAngle;
	_info._size = { 1280.f,40.f };
	_info._flipX = false;
	_info._speed = 4000.f;

	Texture* tex = nullptr;
	Sprite* sp = nullptr;
	FLIPBOOK_INFO info = {};

	info.duration = 0.2;
	info.size = { _info._size.cx, _info._size.cy };
	info.start = 0;
	info.end = 1;
	info.loop = false;

	_flipbook->SetInfo(info);

	tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_10");

	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialLine_1", tex, 0, 1552, 512, 16);
	GET_SINGLE(ResourceManager)->CreateSprite(L"SpecialLine_2", tex, 672, 1552, 512, 16);

	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialLine_1");
	_flipbook->AddSprite(sp);
	sp = GET_SINGLE(ResourceManager)->GetSprite(L"SpecialLine_2");
	_flipbook->AddSprite(sp);

	
}

int Special_Line::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	Super::Flipbook_Update();

	_sumTime += deltaTime;

	float rad = _finalAngle * PI / 180.f;

	Vector finalDir;
	finalDir.x = cosf(rad);
	finalDir.y = sinf(rad);
	finalDir.Normalize();

	if(_dir == 0)
		_info._pos += finalDir * _info._speed * deltaTime;
	else
		_info._pos -= finalDir * _info._speed * deltaTime;

	if (_sumTime > 0.2f)
		return OBJ_DEAD;

	return OBJ_NOEVENT;
}

void Special_Line::Late_Update()
{
}

void Special_Line::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	Super::Render(_renderTarget);
}
