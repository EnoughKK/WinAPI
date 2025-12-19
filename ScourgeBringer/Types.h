#pragma once

#include <cmath>

using int8 = __int8;
using int16 = __int16;
using int32 = __int32;
using int64 = __int64;
using uint8 = unsigned __int8;
using uint16 = unsigned __int16;
using uint32 = unsigned __int32;
using uint64 = unsigned __int64;

struct Vector
{
	Vector() {}
	Vector(float x, float y) : x(x), y(y) {}

	Vector operator+(const Vector& other)
	{
		Vector ret;
		ret.x = x + other.x;
		ret.y = y + other.y;
		return ret;
	}
	Vector operator-(const Vector& other)
	{
		Vector ret;
		ret.x = x - other.x;
		ret.y = y - other.y;
		return ret;
	}
	Vector operator*(float value)
	{
		Vector ret;
		ret.x = x * value;
		ret.y = y * value;
		return ret;
	}
	Vector* operator+=(const Vector& other)
	{
		x += other.x;
		y += other.y;
		return this;
	}
	void operator-=(const Vector& other)
	{
		x -= other.x;
		y -= other.y;
	}
	void operator*=(float value)
	{
		x *= value;
		y *= value;
	}

	bool operator==(const Vector& other)
	{
		if (x == other.x && y == other.y)
			return true;
		else
			return false;
	}

	bool operator!=(const Vector& other)
	{
		if (x == other.x && y == other.y)
			return false;
		else
			return true;
	}

	float LengthSquared()
	{
		return x * x + y * y;
	}

	float Length()
	{
		return sqrt(LengthSquared());
	}

	void Normalize()
	{
		float length = Length();
		if (length < 0.00000000000000001f)
			return;

		x /= length;
		y /= length;
	}

	float x = 0;
	float y = 0;
};

typedef struct ObjectSize
{
	float cx = 10;
	float cy = 10;
}OBJ_SIZE;

