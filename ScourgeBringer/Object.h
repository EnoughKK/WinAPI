#pragma once

typedef struct Object_Info
{
	Vector	_pos;
	OBJ_SIZE _size;
	int _maxHp;
	int	_hp;
	int	_atk;
	int _finalAtk;
	float _speed;
	float _angle;
	bool _flipX;
	float _blend = 1.0f;
	bool onfloor;
	int _blood = 0;
	bool _phinix = false;
	float _phinixDelay = 0.f;
	Vector _prevPos = {};
	Vector _dir;

	bool _smashHit = false;
	bool _isMark = false;
}OBJ_INFO;

class Object
{
public:
	Object();
	virtual ~Object();

public:
	virtual void Init() abstract;
	virtual int	 Update() abstract;
	virtual void Late_Update() abstract;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) abstract;

	void MonsterHitEffect(Vector playerPos);

public:
	Vector	GetPos()					{ return _info._pos; }
	void	SetPos(float x, float y)	{ _info._pos.x = x; _info._pos.y = y;}

	OBJ_SIZE GetSize()					{ return  _info._size; }
	void	SetSize(float cx, float cy) { _info._size.cx = cx; _info._size.cy = cy;}

	int 	GetHp()						{ return _info._hp; }
	void	CalcHp(int hp)				{ _info._hp += hp; }
	int		GetMaxHp()					{ return _info._maxHp; }

	int		GetAtk()					{ return _info._atk; }
	void	PlusAtk(int atk)			{ _info._atk += atk; }
	int&	GetFinalAtk()				{ return _info._finalAtk; }

	float	GetAngle() { return _info._angle; }
	void	SetAngle(float angle) { _info._angle = angle; }

	void	SetBlend(float blend) { _info._blend = blend; }

	bool	GetFlip() { return _info._flipX; }
	void	SetFlip(bool flip) { _info._flipX = flip; }

	void	SetDir(Vector dir)	{ _info._dir = dir; }
	Vector	GetDir()			{ return _info._dir; }
	
	void	SetHp(int hp) { _info._hp = hp; }

	void	SetSpeed(float speed) { _info._speed = speed; }

	int&	GetBlood() { return _info._blood; }
	void	SetBlood(int blood) { _info._blood = blood; }

	Vector GetPrevPos() { return _info._prevPos; }

	const RECT* Get_Rect() const { return &_Rect; }

	bool GetPhinix() { return _info._phinix; }
	void SetPhinix(bool phinix) { _info._phinix = phinix; }

	bool GetSmashHit() { return _info._smashHit; }
	void SetSmashHIt(bool hit, Vector dir) { _info._smashHit = hit; _info._dir = dir; }

	bool GetMark() { return _info._isMark; }

protected:
	void		Update_Rect();

protected:
	OBJ_INFO _info;
	RECT	 _Rect;
};

