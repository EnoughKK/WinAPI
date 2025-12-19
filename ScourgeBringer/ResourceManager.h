#pragma once
#include "pch.h"
#include "Texture.h"
#include "Sprite.h"
#include "FlipBook.h"
#include "Tilemap.h"
#include <wincodec.h>
#include <d2d1.h>
#include "Sound.h"

using namespace std;

class Sound;

class ResourceManager
{
	DECLARE_SINGLE(ResourceManager)

public:
	~ResourceManager();

	void Init(fs::path resourcePath);
	void Release();

	void SetRenderTarget(ID2D1HwndRenderTarget* renderTarget) { _renderTarget = renderTarget; }

	Texture* GetTexture(const wstring& key) { return _textures[key]; }
	Texture* LoadTexture(const wstring& key, const wstring& path);

	Sprite* GetSprite(const wstring& key) { return _sprites[key]; }
	Sprite* CreateSprite(const wstring& key, Texture* texture, float x = 0, float y = 0, float cutx = 0, float cuty = 0);

	void AddFlipbook(const wstring& key, FlipBook* flipbook) { _flipbooks[key] = flipbook; }
	FlipBook* GetFlipbook(const wstring& key) { return _flipbooks[key]; }

	Tilemap* GetTilemap(const wstring& key) { return _tilemaps[key]; }
	Tilemap* CreateTilemap(const wstring& key);
	void SaveTilemap(const wstring& key, const wstring& path);
	Tilemap* LoadTilemap(const wstring& key, const wstring& path);

	Sound* GetSound(const wstring& key) { return _sounds[key]; }
	Sound* LoadSound(const wstring& key, const wstring& path, SoundType type = SoundType::Effect);
	void AddSound(const wstring& key, Sound* sound)
	{
		_sounds[key] = sound;
	}
	const unordered_map<wstring, Sound*>& GetAllSounds() const
	{
		return _sounds;
	}


private:
	fs::path _resourcePath;

	unordered_map<wstring, Texture*> _textures;
	unordered_map<wstring, Sprite*> _sprites;
	unordered_map<wstring, FlipBook*> _flipbooks;
	unordered_map<wstring, Tilemap*> _tilemaps;
	unordered_map<wstring, Sound*> _sounds;

	ID2D1HwndRenderTarget* _renderTarget = nullptr;
	IWICImagingFactory* _wicFactory = nullptr;
};

