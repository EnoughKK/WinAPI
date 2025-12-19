#pragma once
#include "TilemapObject.h"
#include "Player.h"
#include "Background.h"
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
#include "StoreNPC.h"
#include "Item.h"
#include "Item_Egg.h"
#include "Power_Ui.h"
#include "Fly.h"
#include "Bat.h"
#include "Octopus.h"
#include "Spore.h"
#include "Guardian.h"
#include "Potal.h"
#include "MonsterSpawner.h"
#include "Door.h"
#include "Door_Effect.h"
#include "Door_Mark.h"
#include "Map_Normal.h"

class Scene
{
public:
	Scene();
	virtual ~Scene();

public:
	virtual void Init() abstract;
	virtual void Update() abstract;
	virtual void Late_Update() abstract;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget);
	virtual void Release() abstract;

	ChangeLocation GetEndLocation() { return _EndLocation; }
	void SetStartLocation(ChangeLocation loc) { _StartLocation = loc; }

	bool GetIsClear() { return _isClear; }
	void SetIsClear(bool clear) { _isClear = clear; }
protected:
	void Load_Resource();
	void CreateSprite();
	void SetBackground();
	void InitUi();
	void UpdateUi();
	void Key_Input();

protected:
	ChangeLocation _EndLocation = ChangeLocation::None;
	ChangeLocation _StartLocation = ChangeLocation::None;

	bool _isClear = false;

	TilemapObject* _tilemapObject = nullptr;

	bool _isESC = false;
	Object* _menuBack = nullptr;
	Object* _goStartMenuButton = nullptr;

	// Ui
	Object* _bloodNumber1 = nullptr;
	Object* _bloodNumber2 = nullptr;
	Object* _bloodNumber3 = nullptr;

	Object* _bullet1_ui = nullptr;
	Object* _bullet2_ui = nullptr;
	Object* _bullet3_ui = nullptr;
	Object* _bullet4_ui = nullptr;
	Object* _bullet5_ui = nullptr;
	Object* _bullet6_ui = nullptr;
};

