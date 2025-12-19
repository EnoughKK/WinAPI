#pragma once

class Utils
{
public:
	static void DrawText(HDC hdc, Vector pos, const std::wstring& str);

	static void DrawRect(HDC hdc, Vector pos, int32 w, int32 h);

	static void DrawCircle(HDC hdc, Vector pos, int32 radius);

	static void DrawLine(HDC hdc, Vector from, Vector to);

	static void DrawPoint(HDC hdc, POINT point, int32 radius);
};