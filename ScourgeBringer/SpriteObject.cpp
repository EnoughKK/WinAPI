#include "pch.h"
#include "SpriteObject.h"
#include "Sprite.h"
#include "Texture.h"
#include "Camera.h"

SpriteObject::SpriteObject()
{
    _sprite = nullptr;
}

SpriteObject::~SpriteObject()
{
}

void SpriteObject::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	if (_sprite == nullptr)
		return;

    Texture* tex = _sprite->GetTexture();
    OBJ_SIZE rSize = tex->GetSize();

    D2D1_MATRIX_3X2_F oldTransform;
    _renderTarget->GetTransform(&oldTransform);

    Vector screenPos = GET_SINGLE(Camera)->GetRenderPos(_info._pos);

    // 그릴 위치/크기 
    float x = screenPos.x;
    float y = screenPos.y;
    float w = _info._size.cx; // 화면에 표시할 너비
    float h = _info._size.cy; // 화면에 표시할 높이

    // 센터
    D2D1_POINT_2F center = D2D1::Point2F(x, y);

    // 회전
    D2D1_MATRIX_3X2_F rotation = D2D1::Matrix3x2F::Rotation(_info._angle, center);

    // 좌우반전
    D2D1_MATRIX_3X2_F flip = {};
    float sx = _info._flipX ? -1.0f : 1.0f;
    flip = D2D1::Matrix3x2F::Scale(sx, 1.f, center);

    // 계산
    _renderTarget->SetTransform(flip * rotation * oldTransform);

    float left = _sprite->GetPos().x;
    float top = _sprite->GetPos().y;
    float right = left + _sprite->GetCutSize().x;
    float bottom = top + _sprite->GetCutSize().y;


    // 텍스처 그리기
    if (tex && tex->GetBitmap())
    {
        _renderTarget->DrawBitmap(
            tex->GetBitmap(),
            D2D1::RectF(x - w/2, y - h/2, x + w/2, y + h/2),
            _info._blend,
            D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
            D2D1::RectF(left, top, right, bottom)
        );
    }

    _renderTarget->SetTransform(oldTransform);

}

void SpriteObject::UiRender(ID2D1HwndRenderTarget* _renderTarget)
{
    if (_sprite == nullptr)
        return;

    Texture* tex = _sprite->GetTexture();
    OBJ_SIZE rSize = tex->GetSize();

    D2D1_MATRIX_3X2_F oldTransform;
    _renderTarget->GetTransform(&oldTransform);

    // 그릴 위치/크기 
    float x = _info._pos.x;
    float y = _info._pos.y;
    float w = _info._size.cx; // 화면에 표시할 너비
    float h = _info._size.cy; // 화면에 표시할 높이

    // 센터
    D2D1_POINT_2F center = D2D1::Point2F(x, y);

    // 회전
    D2D1_MATRIX_3X2_F rotation = D2D1::Matrix3x2F::Rotation(_info._angle, center);

    // 좌우반전
    D2D1_MATRIX_3X2_F flip = {};
    float sx = _info._flipX ? -1.0f : 1.0f;
    flip = D2D1::Matrix3x2F::Scale(sx, 1.f, center);

    // 계산
    _renderTarget->SetTransform(flip * rotation * oldTransform);

    float left = _sprite->GetPos().x;
    float top = _sprite->GetPos().y;
    float right = left + _sprite->GetCutSize().x;
    float bottom = top + _sprite->GetCutSize().y;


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
