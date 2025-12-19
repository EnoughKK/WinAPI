#pragma once
#include "FlipbookObject.h"
#include <dwrite.h>

class Item : public FlipbookObject
{
	using Super = FlipbookObject;
public:
	Item();
	Item(wstring key);
	~Item();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

public:
	void SetItemType(ItemType type) { _itemType = type; }

private:
	void CreateEgg();
	void CreatePower();
	void CreateShotGun();
	void CreatePury();
	void TextInit();
	void Price();
	void Effect();

private:
	wstring _key = L"";
	ItemType _itemType = ItemType::Egg;

	Object* _item;
	Object* _effect;
	bool _mouseIn = false;
	int _creatCnt = 0;

	IDWriteFactory* _writeFactory = nullptr;
	IDWriteTextFormat* _textFormat = nullptr;
	wstring _text = L"";
	wstring _text2 = L"";

	Object* _bloodNumber1;
	Object* _bloodNumber2;
	Object* _bloodNumber3;
	Object* _bloodCoin;

	int price = 0;
	int pirce1 = 0;
	int pirce2 = 0;
	int pirce3 = 0;
};

