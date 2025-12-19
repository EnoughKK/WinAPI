#include "pch.h"
#include "Camera.h"

void Camera::StartShake(float duration, Strength _strength)
{
    shakeTime = 0.f;
    shakeDelay = 0.f;
    shakeDuration = duration;
    isShaking = true;
    shakeOffset = { 0.f, 0.f };
    strength = _strength;
}

void Camera::Update()
{
    if (!isShaking)
        return;

    switch (strength)
    {
    case Strength::Big :
        BigShake();
        break;
    case Strength::Weak:
        WeakShake();
        break;
    case Strength::Middle:
        MiddleShake();
        break;
    }
    
}

Vector Camera::GetRenderPos(const Vector& worldPos)
{
    return Vector(
        worldPos.x - pos.x + shakeOffset.x,
        worldPos.y - pos.y + shakeOffset.y
    );
}

void Camera::BigShake()
{
    float dt = GET_SINGLE(TimeManager)->GetDeltaTime();
    shakeTime += dt;

    if (shakeTime > shakeDuration)
    {
        shakeOffset = { 0.f, 0.f };
        isShaking = false;
        return;
    }

    shakeDelay += dt;
    if (shakeDelay > 0.01f)
    {
        shakeOffset.x = (rand() % 30) - 15;
        shakeOffset.y = (rand() % 30) - 15;
        shakeDelay = 0.f;
    }
}

void Camera::WeakShake()
{
    float dt = GET_SINGLE(TimeManager)->GetDeltaTime();
    shakeTime += dt;

    if (shakeTime > shakeDuration)
    {
        shakeOffset = { 0.f, 0.f };
        isShaking = false;
        return;
    }

    shakeDelay += dt;
    if (shakeDelay > 0.01f)
    {
        shakeOffset.x = (rand() % 3) - 1;
        shakeOffset.y = (rand() % 3) - 1;
        shakeDelay = 0.f;
    }
}

void Camera::MiddleShake()
{
    float dt = GET_SINGLE(TimeManager)->GetDeltaTime();
    shakeTime += dt;

    if (shakeTime > shakeDuration)
    {
        shakeOffset = { 0.f, 0.f };
        isShaking = false;
        return;
    }

    shakeDelay += dt;
    if (shakeDelay > 0.01f)
    {
        shakeOffset.x = (rand() % 7) - 3;
        shakeOffset.y = (rand() % 7) - 3;
        shakeDelay = 0.f;
    }
}
