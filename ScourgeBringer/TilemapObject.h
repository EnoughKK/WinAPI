#pragma once
#include "Object.h"
#include "Tilemap.h"

class TilemapObject : public Object
{
	using Super = Object;
public:
	TilemapObject();
	virtual ~TilemapObject();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

public:
	void TileCollision_Player();
	bool TileCollision(Object* projectile);

	void SetTilemap(Tilemap* tilemap) { _tilemap = tilemap; }
	Tilemap* GetTilemap() { return _tilemap; }
	void SetOpen(bool isopen) { _openPickTile = isopen; }
	void SetTileID(int32 id) { _chooseTileID = id; }
	int32 GetTileID() { return _chooseTileID; }
	void SetTileOption(int32 option) { _chooseOption = option; }
	void SetType(int32 type) { _type = type; }
	void SetLive(bool islive) { _isLive = islive; };

	void ShakeTile();

private:
	void TilePicking();
	void OptionPicking();
	void RenderSprite(wstring _key, ID2D1HwndRenderTarget* _renderTarget, float x, float y);

private:
	bool _isLive = true;

	Tilemap* _tilemap = nullptr;
	bool _showLine = false;

	int32 _chooseTileID = 0;
	int32 _chooseOption = 0;
	bool _openPickTile = false;
	int32 _type = 0;

	float _shakeTime = 0.f;
	float _shakeDelay = 0.f;
	float _shakeX = 0.f;
	float _shakeY = 0.f;
};

