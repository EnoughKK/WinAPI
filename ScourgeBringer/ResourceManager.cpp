#include "pch.h"
#include "ResourceManager.h"
#include "Texture.h"
#include "Sound.h"

ResourceManager::~ResourceManager()
{
	Release();
}

void ResourceManager::Init(fs::path resourcePath)
{
	_resourcePath = resourcePath;

	// COM 초기화
	CoInitialize(nullptr);

	// WICFactory 생성
	HRESULT hr = CoCreateInstance(
		CLSID_WICImagingFactory,
		nullptr,
		CLSCTX_INPROC_SERVER,
		IID_PPV_ARGS(&_wicFactory)
	);
	if (FAILED(hr))
	{
		// 오류 처리
	}
}

void ResourceManager::Release()
{
	for (auto items : _textures)
		Safe_Delete(items.second);

	_textures.clear();

	for (auto items : _sprites)
		Safe_Delete(items.second);

	_sprites.clear();

	for (auto items : _flipbooks)
		Safe_Delete(items.second);

	_flipbooks.clear();

	for (auto& item : _tilemaps)
		Safe_Delete(item.second);

	_tilemaps.clear();
}

Texture* ResourceManager::LoadTexture(const std::wstring& key, const std::wstring& path)
{
	if (_textures.find(key) != _textures.end())
		return _textures[key];

	fs::path fullpath = _resourcePath / path;

	Texture* texture = new Texture;
	texture->LoadPNG(_renderTarget, _wicFactory, fullpath.c_str());
	_textures[key] = texture;

	return texture;
}

Sprite* ResourceManager::CreateSprite(const wstring& key, Texture* texture, float x, float y, float cutx, float cuty)
{
	if (_sprites.find(key) != _sprites.end())
		return _sprites[key];

	if (cutx == 0)
		cutx = texture->GetSize().cx;

	if (cuty == 0)
		cuty = texture->GetSize().cy;

	Sprite* sprite = new Sprite(texture, x, y, cutx, cuty);
	_sprites[key] = sprite;

	return sprite;
}

Tilemap* ResourceManager::CreateTilemap(const wstring& key)
{
	if (_tilemaps.find(key) != _tilemaps.end())
		return _tilemaps[key];

	Tilemap* tm = new Tilemap();
	_tilemaps[key] = tm;

	return tm;
}

void ResourceManager::SaveTilemap(const wstring& key, const wstring& path)
{
	Tilemap* tilemap = GetTilemap(key);

	fs::path fullPath = _resourcePath / path;
	tilemap->SaveFile(fullPath);
}

Tilemap* ResourceManager::LoadTilemap(const wstring& key, const wstring& path)
{
	Tilemap* tilemap = nullptr;

	if (_tilemaps.find(key) == _tilemaps.end())
		_tilemaps[key] = new Tilemap();

	tilemap = _tilemaps[key];

	fs::path fullPath = _resourcePath / path;
	tilemap->LoadFile(fullPath);

	return tilemap;
}

Sound* ResourceManager::LoadSound(const wstring& key, const wstring& path, SoundType type)
{
	if (_sounds.find(key) != _sounds.end())
		return _sounds[key];

	fs::path fullPath = _resourcePath / path;

	Sound* sound = new Sound();
	sound->LoadWave(fullPath, type);
	_sounds[key] = sound;

	return sound;
}
