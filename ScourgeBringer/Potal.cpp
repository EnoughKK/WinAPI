#include "pch.h"
#include "Potal.h"
#include "PotalEffect.h"

Potal::Potal()
{
}

Potal::Potal(SceneType sceneType, ChangeLocation* pEndloc, ChangeLocation endloc) : _sceneType(sceneType), _pEndloc(pEndloc), _endLoc(endloc)
{
}

Potal::~Potal()
{
}

void Potal::Init()
{
    _info._pos = { 0.f, 0.f };
    _info._size = { 0.f, 0.f };
}

int Potal::Update()
{
    float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();
    Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

    if (GET_SINGLE(CollisionManager)->OnlyCheck(player, this))
    {
        if(_isEffect)
        {
            Object* potal = new PotalEffect;
            potal->Init();
            GET_SINGLE(ObjectManager)->Add(EFFECT, potal);
            _isEffect = false;
            _effectStart = true;

            GET_SINGLE(SoundManager)->Play(L"TreePotal");
        }
        else
        {
            if (!_effectStart)
            {
                *_pEndloc = _endLoc;
                GET_SINGLE(SceneManager)->ChangeScene(_sceneType);

                return CHANGE_SCENE;
            }
        }
    }

    if (_effectStart)
    {
        _effectTime += deltaTime;
        if (_effectTime > 2.1f)
        {
            _effectTime = 0.f;

            *_pEndloc = _endLoc;
            GET_SINGLE(SceneManager)->ChangeScene(_sceneType);

            return CHANGE_SCENE;
        }
    }

    return OBJ_NOEVENT;
}

void Potal::Late_Update()
{
}

void Potal::Render(ID2D1HwndRenderTarget* _renderTarget)
{
}

void Potal::Release()
{
}
