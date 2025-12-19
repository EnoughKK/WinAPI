#include "pch.h"
#include "FlipbookObject.h"

FlipbookObject::FlipbookObject()
{
}

FlipbookObject::~FlipbookObject()
{
    
}

void FlipbookObject::Init()
{
}

void FlipbookObject::Flipbook_Update()
{
	if (_flipbook == nullptr)
		return;

	const FLIPBOOK_INFO& info = _flipbook->GetInfo();

	if (info.loop == false && _idx == info.end)
		return;

	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
	_sumTime += deltaTime;

	int32 frameCount = (info.end - info.start + 1);
	float delta = info.duration / frameCount;

	if (_sumTime >= delta)
	{
		_sumTime = 0.f;
		_idx = (_idx + 1) % frameCount;
	}
}

void FlipbookObject::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	vector<Sprite*> sprites = _flipbook->GetSprite();
	Sprite* sp = sprites[_idx];
	
    Texture* tex = sp->GetTexture();

    D2D1_MATRIX_3X2_F oldTransform;
    _renderTarget->GetTransform(&oldTransform);

    Vector screenPos = GET_SINGLE(Camera)->GetRenderPos(_info._pos);

    // 그릴 위치/크기 
    float x = screenPos.x;
    float y = screenPos.y;
    float w = _flipbook->GetInfo().size.cx; // 화면에 표시할 너비
    float h = _flipbook->GetInfo().size.cy; // 화면에 표시할 높이

    D2D1_POINT_2F center = D2D1::Point2F(x, y);

    // 회전
    D2D1_MATRIX_3X2_F rotation = D2D1::Matrix3x2F::Rotation(_info._angle, center);
    
    // 좌우반전
    D2D1_MATRIX_3X2_F flip = {};
    float sx = _info._flipX ? -1.0f : 1.0f;
    flip = D2D1::Matrix3x2F::Scale(sx, 1.f, center);

    _renderTarget->SetTransform(flip * rotation * oldTransform);

    float left = sp->GetPos().x;
    float top = sp->GetPos().y;
    float right = left + sp->GetCutSize().x;
    float bottom = top + sp->GetCutSize().y;

    // 텍스처 그리기
    if (tex && tex->GetBitmap())
    {
        _renderTarget->DrawBitmap(
            tex->GetBitmap(),
            D2D1::RectF(x - w / 2, y - h / 2, x + w / 2, y + h / 2),
            _info._blend,
            D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
            D2D1::RectF(left, top, right, bottom)
        );
    }

    _renderTarget->SetTransform(oldTransform);
}

void FlipbookObject::SetFlipbook(FlipBook* fb)
{
}

void FlipbookObject::Reset()
{
}
