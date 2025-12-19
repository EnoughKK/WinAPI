#pragma once
#include "ResourceBase.h"

struct Tile
{
	int32 drawID = 0;
	int32 option = 0;
	float sumTime = 0.f;
	int32 idx = 0;
};

class Tilemap : public ResourceBase
{
public:
	Tilemap();
	virtual ~Tilemap() override;

	void LoadFile(const wstring& path);
	void SaveFile(const wstring& path);

	OBJ_SIZE GetMapSize() { return _mapSize; }
	int32 GetTileSize() { return _tileSize; }
	Tile* GetTileAt(Vector pos);
	vector<vector<Tile>>& GetTiles() { return _tiles; }

	void SetMapSize(OBJ_SIZE size);
	void SetTileSize(int32 size);
	void SetPickTileSize(OBJ_SIZE size);

private:
	OBJ_SIZE _mapSize = { WINCX / (float)(_tileSize), WINCY / (float)(_tileSize) };
	int32 _tileSize = 40;
	vector<vector<Tile>> _tiles;
};

