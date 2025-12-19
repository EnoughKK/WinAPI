#pragma once
#include <Windows.h>
#include <dsound.h>
#include <string>
using namespace std;


class Sound;

class SoundManager
{
    DECLARE_SINGLE(SoundManager);

    ~SoundManager();

public:
    void Init(HWND hwnd);

    void Play(const wstring& key, bool loop = false);
    void Stop(const wstring& key);
    void StopAll();

    // BGM 전용
    void PlayBGM(const wstring& key);
    void StopBGM();

    LPDIRECTSOUND GetSoundDevice() { return _soundDevice; }

private:
    LPDIRECTSOUND _soundDevice = nullptr;

    Sound* _currentBGM = nullptr; // 현재 재생 중인 BGM
};
