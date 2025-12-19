#pragma once
#include "ResourceBase.h"
#include <dsound.h>
#include <vector>
#include <filesystem>
using namespace std;
namespace fs = std::filesystem;

class Sound : public ResourceBase
{
public:
    Sound();
    virtual ~Sound();

    bool LoadWave(fs::path fullPath, SoundType type = SoundType::Effect);

    void Play(bool loop = false);
    void Stop(bool reset = true);
    bool IsPlaying() const;

    SoundType GetType() const { return _type; }

private:
    virtual void LoadFile(const wstring& path) {}
    virtual void SaveFile(const wstring& path) {}

private:
    int _bufferPoolCount = 8;  // 자동 설정
    LPDIRECTSOUNDBUFFER _originBuffer = nullptr;
    vector<LPDIRECTSOUNDBUFFER> _buffers;

    SoundType _type = SoundType::Effect;
};
