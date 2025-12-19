#include "pch.h"
#include "StageBoss.h"
#include "Background.h"
#include "Player.h"
#include "Boss.h"
#include "TextButton.h"
#include "PlayerHP_Ui.h"
#include "PlayerHeart.h"
#include "BloodCoin.h"
#include "SkillCoin.h"
#include "BloodNumber.h"
#include "SkillNumber.h"
#include "Bullet_Ui.h"
#include "GunBackground.h"
#include "GunImage.h"
#include "MiniMap.h"
#include "Power_Ui.h"
#include "BossPotal_Sumon.h"
#include "Boss_Potal.h"
#include "Blood_Fly.h"

StageBoss::StageBoss()
{
}

StageBoss::~StageBoss()
{
}

void StageBoss::Init()
{
    Load_Resource();
    CreateSprite();
    SetBackground();
	SetTile();

    if (GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->empty())
    {
        Object* player = new Player;
        player->Init();
        GET_SINGLE(ObjectManager)->Add(PLAYER, player);	
    }

	if (GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		Object* boss = new Boss;
		boss->Init();
		GET_SINGLE(ObjectManager)->Add(BOSS, boss);
	}

	DWriteCreateFactory(
		DWRITE_FACTORY_TYPE_SHARED,
		__uuidof(IDWriteFactory),
		reinterpret_cast<IUnknown**>(&_writeFactory)
	);

	_writeFactory->CreateTextFormat(
		L"Segoe UI",                 // 폰트 이름
		nullptr,
		DWRITE_FONT_WEIGHT_BOLD,
		DWRITE_FONT_STYLE_NORMAL,
		DWRITE_FONT_STRETCH_NORMAL,
		22.0f,                       // 폰트 크기
		L"en-US",
		&_textFormat
	);

	InitUi();
	SetMiniMap();

	Player* player = static_cast<Player*>(GET_SINGLE(ObjectManager)->GetPlayer());

	player->GetBulletCnt() = 6;

	switch (_StartLocation)
	{

	case CL::DOWN:
		player->SetPos(WINCX/2, WINCY - 100.f);
		break;
	case CL::None:
		player->SetPos(620.f, 420.f);
		break;
	}

	GET_SINGLE(SoundManager)->PlayBGM(L"BodyBoulder");
}

void StageBoss::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();

	if (GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		if (_sumTime == 0.f)
		{
			Object* bossPotal_Sumon = new BossPotal_Sumon;
			bossPotal_Sumon->SetPos(WINCX / 2, WINCY / 2 + 5.f);
			bossPotal_Sumon->Init();
			GET_SINGLE(ObjectManager)->Add(DOOR, bossPotal_Sumon);

			GET_SINGLE(SoundManager)->PlayBGM(L"Forest");
		}

		_sumTime += deltaTime;

		if (_sumTime > 1.9)
		{
			if (!_isSumon)
			{
				Object* boss_Potal = new Boss_Potal;
				boss_Potal->SetPos(WINCX / 2, WINCY / 2 - 30.f);
				boss_Potal->Init();
				GET_SINGLE(ObjectManager)->Add(DOOR, boss_Potal);

				Object* potal = new Potal(SceneType::LobbyScene, &_EndLocation, ChangeLocation::None);
				potal->Init();
				potal->SetPos(WINCX / 2, WINCY / 2);
				potal->SetSize(40.f, 40.f);
				static_cast<Potal*>(potal)->SetEffect(true);
				GET_SINGLE(ObjectManager)->Add(POTAL, potal);

				_isSumon = true;
			}
		}
	}

	Key_Input();
	UpdateUi();
	if (_isESC)
	{
		GET_SINGLE(ObjectManager)->Update(UI);
		GET_SINGLE(ObjectManager)->Update(BUTTON);
		GET_SINGLE(ObjectManager)->Update(MOUSEPOINT);
	}
	else
		GET_SINGLE(ObjectManager)->Update();


}

void StageBoss::Late_Update()
{
	GET_SINGLE(ObjectManager)->Late_Update();
}

void StageBoss::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	GET_SINGLE(ObjectManager)->Render(_renderTarget);

	HpAnim(_renderTarget);

	Super::Render(_renderTarget);
}

void StageBoss::Release()
{
}

void StageBoss::SetTile()
{
    TilemapObject* tileObject = new TilemapObject();
    _tilemapObject = tileObject;

    GET_SINGLE(ObjectManager)->Add(TILE, _tilemapObject);

    Tilemap* tm = GET_SINGLE(ResourceManager)->CreateTilemap(L"Stage_Boss");
    tm->SetMapSize({ WINCX / 40.f, WINCY / 40.f });
    tm->SetTileSize(40);

    GET_SINGLE(ResourceManager)->LoadTilemap(L"Stage_Boss", L"Tilemap\\Stage_Boss.txt");

    _tilemapObject->SetTilemap(tm);
}

void StageBoss::Key_Input()
{
	if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::ESC))
	{
		if (_isESC == false)
		{
			_isESC = true;

			_menuBack = new Background;
			_menuBack->Init();
			_menuBack->SetBlend(0.7f);
			GET_SINGLE(ObjectManager)->Add(UI, _menuBack);

			_goStartMenuButton = new TextButton(L"나가기", SceneType::StartScene);
			_goStartMenuButton->Init();
			_goStartMenuButton->SetPos(WINCX / 2, WINCY / 2);
			_goStartMenuButton->SetSize(150, 100);
			GET_SINGLE(ObjectManager)->Add(BUTTON, _goStartMenuButton);
		}
		else
		{
			_isESC = false;
			GET_SINGLE(ObjectManager)->Remove(UI, _menuBack);
			GET_SINGLE(ObjectManager)->Remove(BUTTON, _goStartMenuButton);
		}


	}
}

void StageBoss::HpAnim(ID2D1HwndRenderTarget* _renderTarget)
{
	if (!GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->empty())
	{
		Object* boss = GET_SINGLE(ObjectManager)->GetObjectList(BOSS)->front();
		float hp = boss->GetHp();
		float maxHp = boss->GetMaxHp();

		_animTime += GET_SINGLE(TimeManager)->GetDeltaTime();
		float duration = 2.0f; 

		float progress = min(_animTime / duration, 1.0f);

		ID2D1SolidColorBrush* _brush = nullptr;

		_renderTarget->CreateSolidColorBrush(
			D2D1::ColorF(D2D1::ColorF::Orange),
			&_brush
		);

		Vector renderPosLT = GET_SINGLE(Camera)->GetRenderPos({ 330.f, 30.f });
		Vector renderPosRD = GET_SINGLE(Camera)->GetRenderPos({ 530.f, 50.f });

		wstring text = L"심판자 \"바위거인\"";

		D2D1_RECT_F layoutRect = D2D1::RectF(renderPosLT.x, renderPosLT.y, renderPosRD.x, renderPosRD.y);

		_renderTarget->DrawText(
			text.c_str(),
			static_cast<UINT32>(text.size()),
			_textFormat,
			&layoutRect,
			_brush
		);

		_renderTarget->CreateSolidColorBrush(
			D2D1::ColorF(D2D1::ColorF::Red, 0.1f),
			&_brush
		);

		auto LT = GET_SINGLE(Camera)->GetRenderPos({ 330.f, 70.f });
		auto RD = GET_SINGLE(Camera)->GetRenderPos({ 900.f, 90.f });

		float totalWidth = RD.x - LT.x;

		float easeInOut = (progress < 0.5f)
			? 2 * progress * progress
			: 1 - powf(-2 * progress + 2, 2) / 2;

		float currentRight = LT.x + totalWidth * progress;

		D2D1_RECT_F rect = D2D1::RectF(LT.x, LT.y, currentRight, RD.y);

		_renderTarget->FillRectangle(&rect, _brush);

		_renderTarget->CreateSolidColorBrush(
			D2D1::ColorF(D2D1::ColorF::Red, 1.f),
			&_brush
		);

		renderPosLT = GET_SINGLE(Camera)->GetRenderPos({ 330.f, 70.f });
		renderPosRD = GET_SINGLE(Camera)->GetRenderPos({ 900.f, 90.f });

		float nowHp = 330.f + (570 * (float)hp / (float)maxHp * progress);

		layoutRect = D2D1::RectF(renderPosLT.x, renderPosLT.y, nowHp, renderPosRD.y);

		_renderTarget->FillRectangle(&layoutRect, _brush);

		if (_brush)
			_brush->Release();
	}
}

void StageBoss::SetMiniMap()
{
	Object* mp = new Map_Normal(7);
	mp->Init();
	mp->SetPos(WINCX - 100.f, 100.f);
	GET_SINGLE(ObjectManager)->Add(UI, mp);
}
