#include "pch.h"
#include "Tilemap.h"
#include <fstream>
#include <limits>

Tilemap::Tilemap()
{
}

Tilemap::~Tilemap()
{
}

void Tilemap::LoadFile(const wstring& path)
{
	wifstream ifs(path);
	if (!ifs.is_open())
		return;

	ifs >> _mapSize.cx >> _mapSize.cy;

	ifs.ignore((std::numeric_limits<std::streamsize>::max)(), L'\n');

	SetMapSize(_mapSize);

	for (int y = 0; y < _mapSize.cy; y++)
	{
		wstring line;
		getline(ifs, line);

		wstringstream ss(line);

		for (int x = 0; x < _mapSize.cx; x++)
		{
			ss >> _tiles[y][x].drawID;
		}
	}

	for (int y = 0; y < _mapSize.cy; y++)
	{
		wstring line;
		getline(ifs, line);

		wstringstream ss(line);

		for (int x = 0; x < _mapSize.cx; x++)
		{
			ss >> _tiles[y][x].option;
		}
	}

	ifs.close();
}

void Tilemap::SaveFile(const wstring& path)
{
	wofstream ofs;

	ofs.open(path);

	ofs << _mapSize.cx << endl;
	ofs << _mapSize.cy << endl;

	for (int32 y = 0; y < _mapSize.cy; y++)
	{
		for (int32 x = 0; x < _mapSize.cx; x++)
		{
			ofs << _tiles[y][x].drawID << L" ";
		}

		ofs << L"\n";
	}

	for (int32 y = 0; y < _mapSize.cy; y++)
	{
		for (int32 x = 0; x < _mapSize.cx; x++)
		{
			ofs << _tiles[y][x].option << L" ";
		}

		ofs << L"\n";
	}

	ofs.close();
}

Tile* Tilemap::GetTileAt(Vector pos)
{
	if (pos.x < 0 || pos.x >= _mapSize.cx || pos.y < 0 || pos.y >= _mapSize.cy)
		return nullptr;

	return &_tiles[pos.y][pos.x];
}

void Tilemap::SetMapSize(OBJ_SIZE size)
{
	_mapSize = size;

	_tiles = vector<vector<Tile>>(size.cy, vector<Tile>(size.cx));

	for (int32 y = 0; y < size.cy; y++)
	{
		for (int32 x = 0; x < size.cx; x++)
		{
			_tiles[y][x] = Tile{ 0, 0, 0.f, 0 };
		}
	}
}

void Tilemap::SetTileSize(int32 size)
{
	_tileSize = size;
}

void Tilemap::SetPickTileSize(OBJ_SIZE size)
{
	_mapSize = size;

	_tiles = vector<vector<Tile>>(size.cy, vector<Tile>(size.cx));

	for (int32 y = 0; y < size.cy; y++)
	{
		for (int32 x = 0; x < size.cx; x++)
		{
			_tiles[y][x] = Tile{ 500, 0, 0.f, 0 };
		}
	}

	for (int32 y = 0; y < 3; y++)
	{
		for (int32 x = 0; x < size.cx; x++)
		{
			_tiles[y][x] = Tile{ y * (int)size.cx + x + 1, 0, 0.f, 0 };
		}
	}

	for (int32 y = 3; y < 4; y++)
	{
		for (int32 x = 0; x < size.cx; x++)
		{
			_tiles[y][x] = Tile{ y * (int)size.cx + x * 2 + 1, 0, 0.f, 0 };
			_tiles[y+1][x] = Tile{ y * (int)size.cx + x * 2 + 2, 0, 0.f, 0 };
		}
	}

	int32 y = size.cy - 1;
	for (int32 x = 0; x < 14 * 2; x += 2)
	{
		_tiles[y][x] = Tile{ 300 + x / 2, x / 2, 0.f, 0 };
	}
}
