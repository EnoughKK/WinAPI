#pragma once
#include "ResourceBase.h"
#include <wincodec.h>
#include <d2d1.h>

using namespace std;

class Texture : public ResourceBase
{
public:
	Texture();
	virtual ~Texture();

public:
	Texture* LoadPNG(ID2D1HwndRenderTarget* _renderTarget, IWICImagingFactory* wicFactory, const wstring& path);
	ID2D1Bitmap* GetBitmap() { return _bitmap; }
	void SetSize(float cx, float cy) { _size.cx = cx; _size.cy = cy; }
	OBJ_SIZE GetSize() { return _size; }

private:
	ID2D1Bitmap* _bitmap = {};
	OBJ_SIZE	_size = {};
};

