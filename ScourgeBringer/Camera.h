#pragma once

enum class Strength
{
    Big,
    Weak,
    Middle,
};

class Camera
{
    DECLARE_SINGLE(Camera)

public:
    void StartShake(float duration = 1.f, Strength _strength = Strength::Weak);
    void Update();
    Vector GetRenderPos(const Vector& worldPos);

public:
    void BigShake();
    void WeakShake();
    void MiddleShake();

private:
    Vector pos;        
    Vector shakeOffset;

    float shakeTime = 0.f;
    float shakeDelay = 0.f;
    float shakeDuration = 1.f;
    Strength strength = Strength::Weak;

    bool isShaking = false;


};

