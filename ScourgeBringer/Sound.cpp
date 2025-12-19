#include "pch.h"
#include "Sound.h"
#include "SoundManager.h"
#include <mmsystem.h>

Sound::Sound()
{
}

Sound::~Sound()
{
    for (auto buffer : _buffers)
        if (buffer) buffer->Release();

    if (_originBuffer)
        _originBuffer->Release();
}

bool Sound::LoadWave(fs::path fullPath, SoundType type)
{
    _type = type;
    _bufferPoolCount = (_type == SoundType::BGM) ? 1 : 8;

    if (fullPath.extension() != L".wav") return false;

    HMMIO file = ::mmioOpen((WCHAR*)fullPath.c_str(), NULL, MMIO_READ);
    if (file == 0)
    {
        ::MessageBox(NULL, L"사운드 파일 없음", L"", MB_OK);
        return false;
    }

    MMCKINFO parent = {};
    parent.fccType = mmioFOURCC('W', 'A', 'V', 'E');
    ::mmioDescend(file, &parent, NULL, MMIO_FINDRIFF);

    MMCKINFO child = {};
    child.ckid = mmioFOURCC('f', 'm', 't', ' ');
    ::mmioDescend(file, &child, &parent, MMIO_FINDCHUNK);

    WAVEFORMATEX wft = {};
    ::mmioRead(file, (char*)&wft, sizeof(wft));

    ::mmioAscend(file, &child, 0);
    child.ckid = mmioFOURCC('d', 'a', 't', 'a');
    ::mmioDescend(file, &child, &parent, MMIO_FINDCHUNK);

    DSBUFFERDESC desc = {};
    desc.dwSize = sizeof(DSBUFFERDESC);
    desc.dwFlags = DSBCAPS_STATIC;
    desc.dwBufferBytes = child.cksize;
    desc.lpwfxFormat = &wft;

    if (FAILED(GET_SINGLE(SoundManager)->GetSoundDevice()->CreateSoundBuffer(&desc, &_originBuffer, NULL)))
    {
        ::MessageBox(NULL, L"사운드 버퍼 생성 실패", L"", MB_OK);
        return false;
    }

    void* write1 = nullptr;
    void* write2 = nullptr;
    DWORD len1 = 0, len2 = 0;

    _originBuffer->Lock(0, child.cksize, &write1, &len1, &write2, &len2, 0);

    if (write1) ::mmioRead(file, (char*)write1, len1);
    if (write2) ::mmioRead(file, (char*)write2, len2);

    _originBuffer->Unlock(write1, len1, write2, len2);
    ::mmioClose(file, 0);

    // 버퍼 풀 생성
    _buffers.clear();
    _buffers.reserve(_bufferPoolCount);
    _buffers.push_back(_originBuffer);

    for (int i = 1; i < _bufferPoolCount; ++i)
    {
        LPDIRECTSOUNDBUFFER clone = nullptr;
        if (FAILED(GET_SINGLE(SoundManager)->GetSoundDevice()->DuplicateSoundBuffer(_originBuffer, &clone)))
            continue;
        _buffers.push_back(clone);
    }

    return true;
}

void Sound::Play(bool loop)
{
    for (auto buffer : _buffers)
    {
        DWORD status = 0;
        buffer->GetStatus(&status);

        if (!(status & DSBSTATUS_PLAYING))
        {
            buffer->SetCurrentPosition(0);
            buffer->Play(0, 0, loop ? DSBPLAY_LOOPING : 0);
            return;
        }
    }

    // 모두 재생 중이면 첫 번째 강제 재생
    _buffers[0]->SetCurrentPosition(0);
    _buffers[0]->Play(0, 0, loop ? DSBPLAY_LOOPING : 0);
}

void Sound::Stop(bool reset)
{
    for (auto buffer : _buffers)
    {
        buffer->Stop();
        if (reset) buffer->SetCurrentPosition(0);
    }
}

bool Sound::IsPlaying() const
{
    for (auto buffer : _buffers)
    {
        DWORD status = 0;
        buffer->GetStatus(&status);
        if (status & DSBSTATUS_PLAYING)
            return true;
    }
    return false;
}
