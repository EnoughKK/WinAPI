#include "pch.h"
#include "SoundManager.h"
#include "ResourceManager.h"
#include "Sound.h"

SoundManager::~SoundManager()
{
    if (_soundDevice)
        _soundDevice->Release();
}

void SoundManager::Init(HWND hwnd)
{
    if (FAILED(::DirectSoundCreate(NULL, &_soundDevice, NULL)))
    {
        ::MessageBox(NULL, L"사운드디바이스생성실패", L"SYSTEM ERROR", MB_OK);
        return;
    }

    if (FAILED(_soundDevice->SetCooperativeLevel(hwnd, DSSCL_PRIORITY)))
    {
        ::MessageBox(NULL, L"사운드디바이스 협조레벨 설정", L"SYSTEM ERROR", MB_OK);
        return;
    }
}

void SoundManager::Play(const wstring& key, bool loop)
{
    Sound* sound = GET_SINGLE(ResourceManager)->GetSound(key);
    if (!sound) return;

    if (sound->GetType() == SoundType::BGM)
    {
        PlayBGM(key);
    }
    else
    {
        sound->Play(loop);
    }
}

void SoundManager::Stop(const wstring& key)
{
    Sound* sound = GET_SINGLE(ResourceManager)->GetSound(key);
    if (!sound) return;

    sound->Stop();
}

void SoundManager::StopAll()
{
    auto& sounds = GET_SINGLE(ResourceManager)->GetAllSounds();
    for (auto& pair : sounds)
        pair.second->Stop();
}

void SoundManager::PlayBGM(const wstring& key)
{
    if (_currentBGM)
        _currentBGM->Stop();

    _currentBGM = GET_SINGLE(ResourceManager)->GetSound(key);
    if (_currentBGM)
        _currentBGM->Play(true);
}

void SoundManager::StopBGM()
{
    if (_currentBGM)
        _currentBGM->Stop();
}
