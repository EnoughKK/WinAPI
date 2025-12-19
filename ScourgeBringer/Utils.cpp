#pragma once
#include "pch.h"
#include "Utils.h"


void Utils::DrawText(HDC hdc, Vector pos, const std::wstring& str)
{
	::TextOut(hdc, (int32)pos.x, (int32)pos.y, str.c_str(), static_cast<int32>(str.size()));
}

void Utils::DrawRect(HDC hdc, Vector pos, int32 w, int32 h)
{
	::Rectangle(hdc, (int32)pos.x - (w / 2), (int32)pos.y - (h / 2), (int32)pos.x + (w / 2), (int32)pos.y + (h / 2));
}

void Utils::DrawCircle(HDC hdc, Vector pos, int32 radius)
{
	::Ellipse(hdc, (int32)pos.x - radius, (int32)pos.y - radius, (int32)pos.x + radius, (int32)pos.y + radius);
}

void Utils::DrawPoint(HDC hdc, POINT pos, int32 radius)
{
	::Ellipse(hdc, (int32)pos.x - radius, (int32)pos.y - radius, (int32)pos.x + radius, (int32)pos.y + radius);
}

void Utils::DrawLine(HDC hdc, Vector from, Vector to)
{
	::MoveToEx(hdc, (int32)from.x, (int32)from.y, nullptr);
	::LineTo(hdc, (int32)to.x, (int32)to.y);
}