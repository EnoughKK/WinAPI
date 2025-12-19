#include "pch.h"
#include "TilemapObject.h"
#include "Sprite.h"
#include "Player.h"

TilemapObject::TilemapObject()
{
}

TilemapObject::~TilemapObject()
{
}

void TilemapObject::Init()
{
	_info._pos = { WINCX / 2, WINCY / 2 };
	_info._size = { WINCX,WINCY };
	_info._flipX = false;
	_info._angle = 0.f;
}

int TilemapObject::Update()
{
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::Z))
		_showLine = _showLine ? false : true;

	if (!_isLive)
	{
		if (!_openPickTile && _type == 0)
			TilePicking();
		else if (_openPickTile && _type == 1)
			OptionPicking();

		if (_tilemap == nullptr)
			return OBJ_NOEVENT;
		//if (!_openPickTile && _type == 1)
		//	return OBJ_NOEVENT;

		if (_type == 0)
		{
			TileCollision_Player();
		}
	}


	return OBJ_NOEVENT;
}

void TilemapObject::Late_Update()
{

}

void TilemapObject::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	if (_tilemap == nullptr)
		return;
	if (!_openPickTile && _type == 1)
		return;

	const OBJ_SIZE mapSize = _tilemap->GetMapSize();
	const int32 tileSize = _tilemap->GetTileSize();

	vector<vector<Tile>>& tiles = _tilemap->GetTiles();

	Vector center = { WINCX / 2.f, WINCY / 2.f };

	int32 startX = 0;
	int32 startY = 0;
	int32 endX = mapSize.cx + 1;
	int32 endY = mapSize.cy + 1;

	ID2D1SolidColorBrush* _whiteBrush = nullptr;
	ID2D1SolidColorBrush* _blueBrush = nullptr;
	ID2D1SolidColorBrush* _redBrush = nullptr;

	_renderTarget->CreateSolidColorBrush(
		D2D1::ColorF(D2D1::ColorF::White),
		&_whiteBrush
	);

	_renderTarget->CreateSolidColorBrush(
		D2D1::ColorF(D2D1::ColorF::Blue),
		&_blueBrush
	);

	_renderTarget->CreateSolidColorBrush(
		D2D1::ColorF(D2D1::ColorF::Red),
		&_redBrush
	);

	D2D1_RECT_F layoutRect = {};

	for (int32 y = startY; y <= endY; y++)
	{
		for (int32 x = startX; x <= endX; x++)
		{
			if (x < 0 || x >= mapSize.cx)
				continue;
			if (y < 0 || y >= mapSize.cy)
				continue;

			// 타일 꼭지점
			float rectx_LT = 40.f * x + 2.f;
			float recty_LT = 40.f * y + 2.f;
			float rectx_RD = 40.f * x + 20.f + 16.f;
			float recty_RD = 40.f * y + 20.f + 16.f;

			float rectx_center = 40.f * x + 20.f + _shakeX;
			float recty_center = 40.f * y + 20.f + _shakeY;

			// 그리기용 렉트
			layoutRect = D2D1::RectF(rectx_LT, recty_LT, rectx_RD, recty_RD);

			// 왼쪽 상단 모서리를 기준으로 맞추자
			switch (tiles[y][x].drawID)
			{
			case 0:
			{
				if (_showLine == false)
					break;

				_renderTarget->DrawRectangle(layoutRect, _whiteBrush, 2.0f);
				break;
			}
			case 1:
				RenderSprite(L"Tile_01", _renderTarget, rectx_center , recty_center);
				break;
			case 2:
				RenderSprite(L"Tile_02", _renderTarget, rectx_center, recty_center);
				break;
			case 3:
				RenderSprite(L"Tile_03", _renderTarget, rectx_center, recty_center);
				break;
			case 4:
				RenderSprite(L"Tile_04", _renderTarget, rectx_center, recty_center);
				break;
			case 5:
				RenderSprite(L"Tile_05", _renderTarget, rectx_center, recty_center);
				break;
			case 6:
				RenderSprite(L"Tile_06", _renderTarget, rectx_center, recty_center);
				break;
			case 7:
				RenderSprite(L"Tile_07", _renderTarget, rectx_center, recty_center);
				break;
			case 8:
				RenderSprite(L"Tile_08", _renderTarget, rectx_center, recty_center);
				break;
			case 9:
				RenderSprite(L"Tile_09", _renderTarget, rectx_center, recty_center);
				break;
			case 10:
				RenderSprite(L"Tile_10", _renderTarget, rectx_center, recty_center);
				break;
			case 11:
				RenderSprite(L"Tile_11", _renderTarget, rectx_center, recty_center);
				break;
			case 12:
				RenderSprite(L"Tile_12", _renderTarget, rectx_center, recty_center);
				break;
			case 13:
				RenderSprite(L"Tile_13", _renderTarget, rectx_center, recty_center);
				break;
			case 14:
				RenderSprite(L"Tile_14", _renderTarget, rectx_center, recty_center);
				break;
			case 15:
				RenderSprite(L"Tile_15", _renderTarget, rectx_center, recty_center);
				break;
			case 16:
				RenderSprite(L"Tile_16", _renderTarget, rectx_center, recty_center);
				break;
			case 17:
				RenderSprite(L"Tile_17", _renderTarget, rectx_center, recty_center);
				break;
			case 18:
				RenderSprite(L"Tile_18", _renderTarget, rectx_center, recty_center);
				break;
			case 19:
				RenderSprite(L"Tile_19", _renderTarget, rectx_center, recty_center);
				break;
			case 20:
				RenderSprite(L"Tile_20", _renderTarget, rectx_center, recty_center);
				break;
			case 21:
				RenderSprite(L"Tile_21", _renderTarget, rectx_center, recty_center);
				break;
			case 22:
				RenderSprite(L"Tile_22", _renderTarget, rectx_center, recty_center);
				break;
			case 23:
				RenderSprite(L"Tile_23", _renderTarget, rectx_center, recty_center);
				break;
			case 24:
				RenderSprite(L"Tile_24", _renderTarget, rectx_center, recty_center);
				break;
			case 25:
				RenderSprite(L"Tile_25", _renderTarget, rectx_center, recty_center);
				break;
			case 26:
				RenderSprite(L"Tile_26", _renderTarget, rectx_center, recty_center);
				break;
			case 27:
				RenderSprite(L"Tile_27", _renderTarget, rectx_center, recty_center);
				break;
			case 28:
				RenderSprite(L"Tile_28", _renderTarget, rectx_center, recty_center);
				break;
			case 29:
				RenderSprite(L"Tile_29", _renderTarget, rectx_center, recty_center);
				break;
			case 30:
				RenderSprite(L"Tile_30", _renderTarget, rectx_center, recty_center);
				break;
			case 31:
				RenderSprite(L"Tile_31", _renderTarget, rectx_center, recty_center);
				break;
			case 32:
				RenderSprite(L"Tile_32", _renderTarget, rectx_center, recty_center);
				break;
			case 33:
				RenderSprite(L"Tile_33", _renderTarget, rectx_center, recty_center);
				break;
			case 34:
				RenderSprite(L"Tile_34", _renderTarget, rectx_center, recty_center);
				break;
			case 35:
				RenderSprite(L"Tile_35", _renderTarget, rectx_center, recty_center);
				break;
			case 36:
				RenderSprite(L"Tile_36", _renderTarget, rectx_center, recty_center);
				break;
			case 37:
				RenderSprite(L"Tile_37", _renderTarget, rectx_center, recty_center);
				break;
			case 38:
				RenderSprite(L"Tile_38", _renderTarget, rectx_center, recty_center);
				break;
			case 39:
				RenderSprite(L"Tile_39", _renderTarget, rectx_center, recty_center);
				break;
			case 40:
				RenderSprite(L"Tile_40", _renderTarget, rectx_center, recty_center);
				break;
			case 41:
				RenderSprite(L"Tile_41", _renderTarget, rectx_center, recty_center);
				break;
			case 42:
				RenderSprite(L"Tile_42", _renderTarget, rectx_center, recty_center);
				break;
			case 43:
				RenderSprite(L"Tile_43", _renderTarget, rectx_center, recty_center);
				break;
			case 44:
				RenderSprite(L"Tile_44", _renderTarget, rectx_center, recty_center);
				break;
			case 45:
				RenderSprite(L"uTile_01", _renderTarget, rectx_center, recty_center);
				break;
			case 46:
				RenderSprite(L"uTile_02", _renderTarget, rectx_center, recty_center);
				break;
			case 47:
				RenderSprite(L"uTile_03", _renderTarget, rectx_center, recty_center);
				break;
			case 48:
				RenderSprite(L"uTile_04", _renderTarget, rectx_center, recty_center);
				break;
			case 49:
				RenderSprite(L"uTile_05", _renderTarget, rectx_center, recty_center);
				break;
			case 50:
				RenderSprite(L"uTile_06", _renderTarget, rectx_center, recty_center);
				break;
			case 51:
				RenderSprite(L"uTile_07", _renderTarget, rectx_center, recty_center);
				break;
			case 52:
				RenderSprite(L"uTile_08", _renderTarget, rectx_center, recty_center);
				break;
			case 53:
				RenderSprite(L"uTile_09", _renderTarget, rectx_center, recty_center);
				break;
			case 54:
				RenderSprite(L"uTile_10", _renderTarget, rectx_center, recty_center);
				break;
			case 55:
				RenderSprite(L"uTile_11", _renderTarget, rectx_center, recty_center);
				break;
			case 56:
				RenderSprite(L"uTile_12", _renderTarget, rectx_center, recty_center);
				break;
			case 57:
				RenderSprite(L"Tile_45", _renderTarget, rectx_center, recty_center);
				break;
			case 58:
				RenderSprite(L"Tile_46", _renderTarget, rectx_center, recty_center);
				break;
			case 59:
				RenderSprite(L"Tile_47", _renderTarget, rectx_center, recty_center);
				break;
			case 60:
				RenderSprite(L"Tile_48", _renderTarget, rectx_center, recty_center);
				break;
			case 61:
				RenderSprite(L"Tile_49", _renderTarget, rectx_center, recty_center);
				break;
			case 62:
				RenderSprite(L"Tile_50", _renderTarget, rectx_center, recty_center);
				break;
			case 63:
				RenderSprite(L"Tile_51", _renderTarget, rectx_center, recty_center);
				break;
			case 64:
				RenderSprite(L"Tile_52", _renderTarget, rectx_center, recty_center);
				break;
			case 65:
				RenderSprite(L"Tile_53", _renderTarget, rectx_center, recty_center);
				break;
			case 66:
				RenderSprite(L"Tile_54", _renderTarget, rectx_center, recty_center);
				break;
			case 67:
				RenderSprite(L"Tile_55", _renderTarget, rectx_center, recty_center);
				break;
			case 68:
				RenderSprite(L"Tile_56", _renderTarget, rectx_center, recty_center);
				break;
			case 69:
				RenderSprite(L"Tile_57", _renderTarget, rectx_center, recty_center);
				break;
			case 70:
				RenderSprite(L"Tile_58", _renderTarget, rectx_center, recty_center);
				break;
			case 71:
				RenderSprite(L"Tile_59", _renderTarget, rectx_center, recty_center);
				break;
			case 72:
				RenderSprite(L"Tile_60", _renderTarget, rectx_center, recty_center);
				break;
			case 73:
				RenderSprite(L"Tile_61", _renderTarget, rectx_center, recty_center);
				break;
			case 74:
				RenderSprite(L"Tile_62", _renderTarget, rectx_center, recty_center);
				break;
			case 75:
				RenderSprite(L"Tile_63", _renderTarget, rectx_center, recty_center);
				break;
			case 76:
				RenderSprite(L"Tile_64", _renderTarget, rectx_center, recty_center);
				break;
			case 77:
				RenderSprite(L"Tile_65", _renderTarget, rectx_center, recty_center);
				break;
			case 78:
				RenderSprite(L"Tile_66", _renderTarget, rectx_center, recty_center);
				break;
			case 79:
				RenderSprite(L"Tile_67", _renderTarget, rectx_center, recty_center);
				break;
			case 80:
				RenderSprite(L"Tile_68", _renderTarget, rectx_center, recty_center);
				break;
			case 81:
				RenderSprite(L"Tile_69", _renderTarget, rectx_center, recty_center);
				break;
			case 82:
				RenderSprite(L"Tile_70", _renderTarget, rectx_center, recty_center);
				break;
			case 83:
				RenderSprite(L"Tile_71", _renderTarget, rectx_center, recty_center);
				break;
			case 84:
				RenderSprite(L"Tile_72", _renderTarget, rectx_center, recty_center);
				break;
			case 85:
				RenderSprite(L"Tile_73", _renderTarget, rectx_center, recty_center);
				break;
			case 86:
				RenderSprite(L"Tile_74", _renderTarget, rectx_center, recty_center);
				break;
			case 87:
				RenderSprite(L"Tile_75", _renderTarget, rectx_center, recty_center);
				break;
			case 88:
				RenderSprite(L"Tile_76", _renderTarget, rectx_center, recty_center);
				break;
			case 89:
				RenderSprite(L"Tile_77", _renderTarget, rectx_center, recty_center);
				break;
			case 90:
				RenderSprite(L"Tile_78", _renderTarget, rectx_center, recty_center);
				break;
			case 91:
				RenderSprite(L"Tile_79", _renderTarget, rectx_center, recty_center);
				break;
			case 92:
				RenderSprite(L"Tile_80", _renderTarget, rectx_center, recty_center);
				break;
			case 93:
				RenderSprite(L"Tile_81", _renderTarget, rectx_center, recty_center);
				break;
			case 94:
				RenderSprite(L"Tile_82", _renderTarget, rectx_center, recty_center);
				break;
			case 95:
				RenderSprite(L"Tile_83", _renderTarget, rectx_center, recty_center);
				break;
			case 96:
				RenderSprite(L"Tile_84", _renderTarget, rectx_center, recty_center);
				break;
			case 97:
				RenderSprite(L"Tile_85", _renderTarget, rectx_center, recty_center);
				break;
			case 98:
				RenderSprite(L"Tile_86", _renderTarget, rectx_center, recty_center);
				break;
			case 99:
				RenderSprite(L"Tile_87", _renderTarget, rectx_center, recty_center);
				break;
			case 100:
				RenderSprite(L"Tile_88", _renderTarget, rectx_center, recty_center);
				break;
			case 101:
				RenderSprite(L"Tile_89", _renderTarget, rectx_center, recty_center);
				break;
			case 102:
				RenderSprite(L"Tile_90", _renderTarget, rectx_center, recty_center);
				break;
			case 103:
				RenderSprite(L"Tile_91", _renderTarget, rectx_center, recty_center);
				break;
			case 104:
				RenderSprite(L"Tile_92", _renderTarget, rectx_center, recty_center);
				break;
			case 105:
				RenderSprite(L"Tile_93", _renderTarget, rectx_center, recty_center);
				break;
			case 106:
				RenderSprite(L"Tile_94", _renderTarget, rectx_center, recty_center);
				break;
			case 107:
				RenderSprite(L"Tile_95", _renderTarget, rectx_center, recty_center);
				break;
			case 108:
				RenderSprite(L"Tile_96", _renderTarget, rectx_center, recty_center);
				break;
			case 109:
				RenderSprite(L"Tile_97", _renderTarget, rectx_center, recty_center);
				break;
			case 110:
				RenderSprite(L"Tile_98", _renderTarget, rectx_center, recty_center);
				break;
			case 111:
				RenderSprite(L"Tile_99", _renderTarget, rectx_center, recty_center);
				break;
			case 112:
				RenderSprite(L"Tile_100", _renderTarget, rectx_center, recty_center);

				break;
			case 300: 
				if (_openPickTile && _type == 1)
				{
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);
					break;
				}
				break;
			case 301: // 상 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
					break;
				}
				break;
			case 302: // 하 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->CreateSolidColorBrush(
						D2D1::ColorF(D2D1::ColorF::Red),
						&_redBrush
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
				}
				break;
			case 303: // 좌 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_LT, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
				}
				break;
			case 304: // 우 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->CreateSolidColorBrush(
						D2D1::ColorF(D2D1::ColorF::Red),
						&_redBrush
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_RD, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
				}
				break;
			case 305: // 좌상 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->CreateSolidColorBrush(
						D2D1::ColorF(D2D1::ColorF::Red),
						&_redBrush
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_LT, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
				}
				break;
			case 306: // 좌하 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->CreateSolidColorBrush(
						D2D1::ColorF(D2D1::ColorF::Blue),
						&_blueBrush
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),
						D2D1::Point2F(rectx_RD, recty_RD),     
						_redBrush,
						4.0f                      
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),    
						D2D1::Point2F(rectx_LT, recty_RD),     
						_redBrush,
						4.0f                   
					);
				}
				break;
			case 307: // 우상 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->CreateSolidColorBrush(
						D2D1::ColorF(D2D1::ColorF::Red),
						&_redBrush
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),
						D2D1::Point2F(rectx_RD, recty_LT),
						_redBrush,
						4.0f
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_RD, recty_LT),
						D2D1::Point2F(rectx_RD, recty_RD),
						_redBrush,
						4.0f
					);
				}
				break;
			case 308: // 우하 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),
						D2D1::Point2F(rectx_RD, recty_RD),
						_redBrush,
						4.0f
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_RD, recty_LT),
						D2D1::Point2F(rectx_RD, recty_RD),
						_redBrush,
						4.0f
					);
				}
				break;
			case 309: // 상좌하 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_LT, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
				}
				break;
			case 310: // 좌하우 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_RD, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_LT, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
				}
				break;
			case 311: // 하우상 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->CreateSolidColorBrush(
						D2D1::ColorF(D2D1::ColorF::Blue),
						&_blueBrush
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_RD, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
				}
				break;
			case 312: // 하우상 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_RD, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_LT, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
				}
				break;
			case 313: // 전체 충돌
				if (_openPickTile && _type == 1)
				{
					// 바탕 흰색
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);


					// 충돌 o
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_RD, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_LT, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_redBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);
				}
				break;
			case 314:
				if (_openPickTile && _type == 1)
				{
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);

					// 충돌 x
					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_LT),     // 시작점
						D2D1::Point2F(rectx_RD, recty_RD),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawLine(
						D2D1::Point2F(rectx_LT, recty_RD),     // 시작점
						D2D1::Point2F(rectx_RD, recty_LT),     // 끝점
						_blueBrush,                    // 색상 브러시
						4.0f                       // 두께(선 굵기)
					);

					_renderTarget->DrawRectangle(layoutRect, _blueBrush, 4.0f);
					break;

				}
			default:
				if (_openPickTile && _type == 1)
				{
					_renderTarget->FillRectangle(layoutRect, _whiteBrush);
					_renderTarget->DrawRectangle(layoutRect, _whiteBrush, 4.0f);
					break;
				}
				break;
			}
		}
	}

	if (_whiteBrush)
		_whiteBrush->Release();
	if (_blueBrush)
		_blueBrush->Release();
	if (_redBrush)
		_redBrush->Release();
}

void TilemapObject::TileCollision_Player()
{
	Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetPlayer());

	const OBJ_SIZE mapSize = _tilemap->GetMapSize();
	const int32 tileSize = _tilemap->GetTileSize();

	vector<vector<Tile>>& tiles = _tilemap->GetTiles();

	Vector center = { WINCX / 2.f, WINCY / 2.f };

	int32 startX = 0;
	int32 startY = 0;
	int32 endX = mapSize.cx;
	int32 endY = mapSize.cy;

	for (int32 y = startY; y <= endY; y++)
	{
		for (int32 x = startX; x <= endX; x++)
		{
			if (x < 0 || x >= mapSize.cx)
				continue;
			if (y < 0 || y >= mapSize.cy)
				continue;

			Vector TilePos = { x * 40.f + tileSize * 0.5f, y * 40.f + tileSize * 0.5f };
			OBJ_SIZE TileSize = { (float)tileSize, (float)tileSize };

			switch (tiles[y][x].option)
			{
			case 0:
				break;
			case 1: // 상 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(player, TilePos, TileSize))
					{
						if(player->GetJumpSpeed() < 0.f)
							player->InitJump();

						player->SetDownJump(false);

						player->SetSlide(false);
					}
				}
				break;
			case 2:// 하 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Down(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() > 0.f)
							player->SetJumpSpeed(0.f);
					}
				}
				break;
			case 3:// 좌 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(player, TilePos, TileSize))
					{
						// 좌 충돌시
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(false);
						//}
					}
				}
				break;
			case 4:// 우 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(player, TilePos, TileSize))
					{
						// 우 충돌시
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(true);
						//}
					}
				}
				break;
			case 5:// 좌상 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() < 0.f)
							player->InitJump();

						player->SetDownJump(false);
						player->SetSlide(false);
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(player, TilePos, TileSize))
					{
						// 좌 충돌시
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(false);
						//}
					}
				}
				break;
			case 6:// 좌하 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Down(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() > 0.f)
							player->SetJumpSpeed(0.f);
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(player, TilePos, TileSize))
					{
						// 좌 충돌시
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(false);
						//}
					}
				}
				break;
			case 7:// 우상 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() < 0.f)
							player->InitJump();

						player->SetDownJump(false);
						player->SetSlide(false);
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(player, TilePos, TileSize))
					{
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(true);
						//}
					}
				}
				break;
			case 8:// 우하 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Down(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() > 0.f)
							player->SetJumpSpeed(0.f);
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(player, TilePos, TileSize))
					{
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(true);
						//}
					}
				}
				break;
			case 9:// 상좌하 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() < 0.f)
							player->InitJump();

						player->SetDownJump(false);
						player->SetSlide(false);
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(player, TilePos, TileSize))
					{
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(false);
						//}
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Down(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() > 0.f)
							player->SetJumpSpeed(0.f);
					}
				}
				break;
			case 10:// 좌하우 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(player, TilePos, TileSize))
					{
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(false);
						//}
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Down(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() > 0.f)
							player->SetJumpSpeed(0.f);
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(player, TilePos, TileSize))
					{
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(true);
						//}
					}
				}
				break;
			case 11:// 하우상 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() < 0.f)
							player->InitJump();

						player->SetDownJump(false);
						//player->SetSlide(false);
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(player, TilePos, TileSize))
					{
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(true);
						//}
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Down(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() > 0.f)
							player->SetJumpSpeed(0.f);
					}
				}
				break;
			case 12:// 좌상우 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(player, TilePos, TileSize))
					{
						if (player->GetJumpSpeed() < 0.f)
							player->InitJump();

						player->SetDownJump(false);
						//player->SetSlide(false);
					}

					if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(player, TilePos, TileSize))
					{
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(false);
						//}
					}
					if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(player, TilePos, TileSize))
					{
						//if (player->GetJumpSpeed() != 0)
						//{
						//	player->SetSlide(true);
						//	player->SetWallDir(true);
						//}
					}
				}
				break;
			case 13:// 선 충돌
				if (!GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
				{
					Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front());

					if(GET_SINGLE(CollisionManager)->CollisionLine(player, TilePos, TileSize, player->GetDownJump()))
					{
						if (player->GetJumpSpeed() < 0.f)
							player->InitJump();

						player->SetDownJump(false);
					}

				}
				break;
			default:
				break;
			}
		}
	}
}

bool TilemapObject::TileCollision(Object* projectile)
{
	const OBJ_SIZE mapSize = _tilemap->GetMapSize();
	const int32 tileSize = _tilemap->GetTileSize();

	vector<vector<Tile>>& tiles = _tilemap->GetTiles();

	Vector center = { WINCX / 2.f, WINCY / 2.f };

	int32 startX = 0;
	int32 startY = 0;
	int32 endX = mapSize.cx;
	int32 endY = mapSize.cy;

	for (int32 y = startY; y <= endY; y++)
	{
		for (int32 x = startX; x <= endX; x++)
		{
			if (x < 0 || x >= mapSize.cx)
				continue;
			if (y < 0 || y >= mapSize.cy)
				continue;

			Vector TilePos = { x * 40.f + tileSize * 0.5f, y * 40.f + tileSize * 0.5f };
			OBJ_SIZE TileSize = { (float)tileSize, (float)tileSize };

			switch (tiles[y][x].option)
			{
			case 0:
				break;
			case 1: // 상 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(projectile, TilePos, TileSize))
				{
					if (projectile->GetSmashHit())
					{
						Vector finalDir = projectile->GetDir();
						projectile->SetDir({ finalDir.x, -finalDir.y });
					}

					return true;
				}
				break;
			case 2:// 하 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Down(projectile, TilePos, TileSize))
				{
					if (projectile->GetSmashHit())
					{
						Vector finalDir = projectile->GetDir();
						projectile->SetDir({ finalDir.x, -finalDir.y });
					}

					return true;
				}
				break;
			case 3:// 좌 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(projectile, TilePos, TileSize))
				{
					if (projectile->GetSmashHit())
					{
						Vector finalDir = projectile->GetDir();
						projectile->SetDir({ -finalDir.x, finalDir.y });
					}

					return true;
				}
				break;
			case 4:// 우 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(projectile, TilePos, TileSize))
				{
					if (projectile->GetSmashHit())
					{
						Vector finalDir = projectile->GetDir();
						projectile->SetDir({ -finalDir.x, finalDir.y });
					}

					return true;
				}
				break;
			case 5:// 좌상 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Up(projectile, TilePos, TileSize))
				{
					if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(projectile, TilePos, TileSize))
					{
						if (projectile->GetSmashHit())
						{
							Vector finalDir = projectile->GetDir();
							projectile->SetDir({ -finalDir.x, finalDir.y });
						}
					}
					if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(projectile, TilePos, TileSize))
					{
						if (projectile->GetSmashHit())
						{
							Vector finalDir = projectile->GetDir();
							projectile->SetDir({ finalDir.x, -finalDir.y });
						}
					}

					return true;
				}
				break;
			case 6:// 좌하 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Down(projectile, TilePos, TileSize))
				{
					if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(projectile, TilePos, TileSize))
					{
						if (projectile->GetSmashHit())
						{
							Vector finalDir = projectile->GetDir();
							projectile->SetDir({ -finalDir.x, finalDir.y });
						}
					}
					if (GET_SINGLE(CollisionManager)->Collision_Tile_Down(projectile, TilePos, TileSize))
					{
						if (projectile->GetSmashHit())
						{
							Vector finalDir = projectile->GetDir();
							projectile->SetDir({ finalDir.x, -finalDir.y });
						}
					}
					return true;
				}
				break;
			case 7:// 우상 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Up(projectile, TilePos, TileSize))
				{
					if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(projectile, TilePos, TileSize))
					{
						if (projectile->GetSmashHit())
						{
							Vector finalDir = projectile->GetDir();
							projectile->SetDir({ -finalDir.x, finalDir.y });
						}
					}
					if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(projectile, TilePos, TileSize))
					{
						if (projectile->GetSmashHit())
						{
							Vector finalDir = projectile->GetDir();
							projectile->SetDir({ finalDir.x, -finalDir.y });
						}
					}

					return true;
				}
				break;
			case 8:// 우하 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Down(projectile, TilePos, TileSize))
				{
					if (GET_SINGLE(CollisionManager)->Collision_Tile_Down(projectile, TilePos, TileSize))
					{
						if (projectile->GetSmashHit())
						{
							Vector finalDir = projectile->GetDir();
							projectile->SetDir({ finalDir.x, -finalDir.y });
						}
					}
					if (GET_SINGLE(CollisionManager)->Collision_Tile_Right(projectile, TilePos, TileSize))
					{
						if (projectile->GetSmashHit())
						{
							Vector finalDir = projectile->GetDir();
							projectile->SetDir({ -finalDir.x, finalDir.y });
						}
					}

					return true;
				}
				break;
			case 9:// 상좌하 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Up(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Down(projectile, TilePos, TileSize))
				{
					return true;
				}
				break;
			case 10:// 좌하우 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Right(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Down(projectile, TilePos, TileSize))
				{
					return true;
				}
				break;
			case 11:// 하우상 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Right(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Down(projectile, TilePos, TileSize))
				{
					return true;
				}
				break;
			case 12:// 좌상우 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Left(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Right(projectile, TilePos, TileSize)
					|| GET_SINGLE(CollisionManager)->Collision_Tile_Up(projectile, TilePos, TileSize))
				{
					return true;
				}
				break;
			case 13:// 선 충돌
				if (GET_SINGLE(CollisionManager)->Collision_Tile_Up(projectile, TilePos, TileSize))
				{
					return true;
				}
				break;
			default:
				return false;
				break;
			}
		}
	}

	return false;
}

void TilemapObject::ShakeTile()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	_shakeTime += deltaTime;
	_shakeDelay += deltaTime;

	if (_shakeDelay > 0.02 && _shakeTime < 0.16)
	{
		_shakeX = (rand() % 7) - 3;
		_shakeY = (rand() % 7) - 3;

		_shakeDelay = 0.f;
	}

	if (_shakeTime > 0.16f)
	{
		_shakeX = 0;
		_shakeY = 0;
		_shakeTime = 0.f;
		_shakeDelay = 0.f;
	}	
}

void TilemapObject::TilePicking()
{
	if (_openPickTile)
		return;

	if (GET_SINGLE(InputManager)->GetButton(KeyType::LeftMouse))
	{
		POINT mousePos = GET_SINGLE(InputManager)->GetMousePos();
		int32 posX = mousePos.x;
		int32 posY = mousePos.y;

		float x = posX / 40.f;
		float y = posY / 40.f;

		Tile* tile = _tilemap->GetTileAt({ x, y });
		if (tile)
		{
			tile->drawID = _chooseTileID;
			tile->option = _chooseOption;
		}
	}

	if (GET_SINGLE(InputManager)->GetButton(KeyType::RightMouse))
	{
		POINT mousePos = GET_SINGLE(InputManager)->GetMousePos();
		int32 posX = mousePos.x;
		int32 posY = mousePos.y;

		float x = posX / 40.f;
		float y = posY / 40.f;

		Tile* tile = _tilemap->GetTileAt({ x, y });
		if (tile)
		{
			tile->drawID = 0;
			tile->option = 0;
		}
	}

}

void TilemapObject::OptionPicking()
{
	if (GET_SINGLE(InputManager)->GetButton(KeyType::LeftMouse))
	{
		POINT mousePos = GET_SINGLE(InputManager)->GetMousePos();
		int32 posX = mousePos.x;
		int32 posY = mousePos.y;

		float x = posX / 40.f;
		float y = posY / 40.f;

		Tile* tile = _tilemap->GetTileAt({ x, y });
		if (tile)
		{
			Object* tilemap = GET_SINGLE(ObjectManager)->GetObjectList(TILE)->front();

			if ((int32)y == _tilemap->GetMapSize().cy - 1)
				static_cast<TilemapObject*>(tilemap)->SetTileOption(tile->option);
			else
				static_cast<TilemapObject*>(tilemap)->SetTileID(tile->drawID);
		}
	}
}

void TilemapObject::RenderSprite(wstring _key, ID2D1HwndRenderTarget* _renderTarget, float x, float y)
{
	Sprite* _sprite = nullptr;
	_sprite = GET_SINGLE(ResourceManager)->GetSprite(_key);

	if (_sprite == nullptr)
		return;

	Texture* tex = _sprite->GetTexture();
	OBJ_SIZE rSize = tex->GetSize();

	D2D1_MATRIX_3X2_F oldTransform;
	_renderTarget->GetTransform(&oldTransform);

	float w = 40.f; // 화면에 표시할 너비
	float h = 40.f; // 화면에 표시할 높이

	// 센터
	D2D1_POINT_2F center = D2D1::Point2F(x, y);

	// 회전
	D2D1_MATRIX_3X2_F rotation = D2D1::Matrix3x2F::Rotation(_info._angle, center);

	// 좌우반전
	D2D1_MATRIX_3X2_F flip = {};
	float sx = _info._flipX ? -1.0f : 1.0f;
	flip = D2D1::Matrix3x2F::Scale(sx, 1.f, center);

	// 계산
	_renderTarget->SetTransform(flip * rotation * oldTransform);

	float left = _sprite->GetPos().x;
	float top = _sprite->GetPos().y;
	float right = left + _sprite->GetCutSize().x;
	float bottom = top + _sprite->GetCutSize().y;

	Vector screenPos = GET_SINGLE(Camera)->GetRenderPos({ x, y });

	// 텍스처 그리기
	if (tex && tex->GetBitmap())
	{
		_renderTarget->DrawBitmap(
			tex->GetBitmap(),
			D2D1::RectF(screenPos.x - w / 2, screenPos.y - h / 2, screenPos.x + w / 2, screenPos.y + h / 2),
			1.f,
			D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR,
			D2D1::RectF(left, top, right, bottom)
		);
	}

	_renderTarget->SetTransform(oldTransform);
}
