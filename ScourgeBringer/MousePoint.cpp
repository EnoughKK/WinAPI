#include "pch.h"
#include "MousePoint.h"

MousePoint::MousePoint()
{
}

MousePoint::~MousePoint()
{
}

void MousePoint::Init()
{
    POINT mousePos = GET_SINGLE(InputManager)->GetMousePos();

    _info._pos = { (float)mousePos.x, (float)mousePos.y };
    _info._size = { 80.f, 80.f };

    CreateSprite();

    _sprite = GET_SINGLE(ResourceManager)->GetSprite(L"Mouse_Point");
}

int MousePoint::Update()
{
    POINT mousePos = GET_SINGLE(InputManager)->GetMousePos();

    _info._pos = { (float)mousePos.x, (float)mousePos.y };

    return OBJ_NOEVENT;
}

void MousePoint::Late_Update()
{
}

void MousePoint::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);
}

void MousePoint::Release()
{
}

void MousePoint::CreateSprite()
{
    Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_0");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Mouse_Point", tex, 1696, 160, 32, 32);
}
