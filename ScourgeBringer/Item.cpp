#include "pch.h"
#include "Item.h"
#include "Item_Egg.h"
#include "Item_Power.h"
#include "Item_ShotGun.h"
#include "HoldOnEffect.h"
#include "ItemDelete.h"
#include "BloodNumber.h"
#include "BloodCoin.h"
#include "Player.h"
#include "Pet.h"
#include "Pury_item.h"

Item::Item()
{
}

Item::Item(wstring key) : _key(key)
{
}

Item::~Item()
{

}

void Item::Init()
{
    _flipbook = new FlipBook;

    GET_SINGLE(ResourceManager)->AddFlipbook(_key, _flipbook);

    _info._size = { 90.f, 90.f };
    _info._flipX = false;
    _info._angle = 0.f;
    _info._hp = 1;
    _info._blood = 0.f;

    Texture* tex = nullptr;
    Sprite* sp = nullptr;
    FLIPBOOK_INFO info = {};

    info.duration = 0.4f;
    info.size = { 90.f, 90.f };
    info.start = 0;
    info.end = 3;
    info.loop = true;

    _flipbook->SetInfo(info);

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_3");

    {
        GET_SINGLE(ResourceManager)->CreateSprite(L"Item_1", tex, 64, 1056, 32, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Item_2", tex, 96, 1056, 32, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Item_3", tex, 128, 1056, 32, 32);
        GET_SINGLE(ResourceManager)->CreateSprite(L"Item_4", tex, 160, 1056, 32, 32);
    }

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Item_1");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Item_2");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Item_3");
    _flipbook->AddSprite(sp);

    sp = GET_SINGLE(ResourceManager)->GetSprite(L"Item_4");
    _flipbook->AddSprite(sp);

    switch (_itemType)
    {
    case ItemType::Egg :
        CreateEgg();
        break;
    case ItemType::Power:
        CreatePower();
        break;
    case ItemType::ShotGun:
        CreateShotGun();
        break;
    case ItemType::Pury:
        CreatePury();
        break;
    }

    DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&_writeFactory)
    );

    _writeFactory->CreateTextFormat(
        L"Pretendard SemiBold",                 // 폰트 이름
        nullptr,
        DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,
        25.0f,                       // 폰트 크기
        L"en-US",
        &_textFormat
    );

    TextInit();

    if(_key != L"Pury")
        Price();
}

int Item::Update()
{
    POINT mousePos = GET_SINGLE(InputManager)->GetMousePos();
    Object* player = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front();

    float l = _info._pos.x - _info._size.cx / 2;
    float r = _info._pos.x + _info._size.cx / 2;
    float t = _info._pos.y - _info._size.cy / 2;
    float d = _info._pos.y + _info._size.cy / 2;

    bool mouseIn = (mousePos.x > l && mousePos.x < r && mousePos.y > t && mousePos.y < d);

    if (mouseIn)
    {
        if (!_mouseIn)
        {
            _mouseIn = true;

            _effect = new HoldOnEffect;
            _effect->SetPos(_info._pos.x, _info._pos.y);
            _effect->Init();
            GET_SINGLE(ObjectManager)->Add(ITEMON, _effect);
        }
        
        if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::LeftMouse))
        {
            if (player->GetBlood() >= price)
            {
                player->GetBlood() -= price;

                Effect();

                GET_SINGLE(SoundManager)->Play(L"ItemBuy");


                Object* itemDelete = new ItemDelete;
                itemDelete->SetPos(_info._pos.x, _info._pos.y);
                itemDelete->Init();
                GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, itemDelete);

                _info._hp = 0;
                _effect->SetHp(0);
                _item->SetHp(0);

                if (_key != L"Pury")
                {
                    _bloodNumber1->SetHp(0);
                    _bloodNumber2->SetHp(0);
                    _bloodNumber3->SetHp(0);
                    _bloodCoin->SetHp(0);
                }

            }
            else
            {
                _effect->SetHp(0);
                _effect = new HoldOnEffect;
                _effect->SetPos(_info._pos.x, _info._pos.y);
                _effect->Init();
                GET_SINGLE(ObjectManager)->Add(ITEMON, _effect);
            }

        }
    }
    else if (_mouseIn && !mouseIn)
    {
        _mouseIn = false;
        _effect->SetHp(0);
    }

    Super::Flipbook_Update();

    if (_info._hp <= 0)
        return OBJ_DEAD;

    return OBJ_NOEVENT;
}

void Item::Late_Update()
{
}

void Item::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    Super::Render(_renderTarget);

    if (_mouseIn)
    {
        // 브러쉬
        ID2D1SolidColorBrush* _textBrush = nullptr;

        _renderTarget->CreateSolidColorBrush(
            D2D1::ColorF(D2D1::ColorF::Orange),
            &_textBrush
        );

        // 출력 위치와 크기 지정
        D2D1_RECT_F layoutRect = D2D1::RectF(_info._pos.x - 80.f, _info._pos.y - 120.f,
            _info._pos.x + 80.f, _info._pos.y - 90.f);


        _renderTarget->DrawText(
            _text.c_str(),
            static_cast<UINT32>(_text.size()),
            _textFormat,
            &layoutRect,
            _textBrush
        );

        _renderTarget->CreateSolidColorBrush(
            D2D1::ColorF(1.0f, 0.384f, 0.713f),
            &_textBrush
        );

        // 출력 위치와 크기 지정
        layoutRect = D2D1::RectF(_info._pos.x - 80.f, _info._pos.y - 85.f,
            _info._pos.x + 200.f, _info._pos.y - 55.f);

        //_renderTarget->FillRectangle(&layoutRect, _textBrush);

        _renderTarget->DrawText(
            _text2.c_str(),
            static_cast<UINT32>(_text2.size()),
            _textFormat,
            &layoutRect,
            _textBrush
        );



        if (_textBrush)
            _textBrush->Release();
    }
}

void Item::CreateEgg()
{
    _item = new Item_Egg;
    _item->SetPos(_info._pos.x, _info._pos.y);
    _item->Init();
    GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, _item);
}

void Item::CreatePower()
{
    _item = new Item_Power;
    _item->SetPos(_info._pos.x, _info._pos.y);
    _item->Init();
    GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, _item);
}

void Item::CreateShotGun()
{
    _item = new Item_ShotGun;
    _item->SetPos(_info._pos.x, _info._pos.y);
    _item->Init();
    GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, _item);
}

void Item::CreatePury()
{
    _item = new Pury_item;
    _item->SetPos(_info._pos.x, _info._pos.y);
    _item->Init();
    GET_SINGLE(ObjectManager)->Add(ITEMEFFECT, _item);
}

void Item::TextInit()
{
    switch (_itemType)
    {
    case ItemType::Egg:
        _text = L"이상한 알";
        _text2 = L"생명력 2포인트 회복";
        break;
    case ItemType::Power:
        _text = L"스테로이드";
        _text2 = L"장검피해 50% 증가";
        break;
    case ItemType::ShotGun:
        _text = L"더블 샷건";
        _text2 = L"더블 샷건 장착";
        break;
    case ItemType::Pury:
        _text = L"퓨리";
        _text2 = L"스커지브링어의 비기";
        break;
    }
}

void Item::Price()
{
    switch (_itemType)
    {
    case ItemType::Egg:
        price = 210;
        pirce1 = 0;
        pirce2 = 6;
        pirce3 = 2;
        break;
    case ItemType::Power:
        price = 270;
        pirce1 = 0;
        pirce2 = 3;
        pirce3 = 3;
        break;
    case ItemType::ShotGun:
        price = 450;
        pirce1 = 0;
        pirce2 = 9;
        pirce3 = 4;
        break;
    }

    _bloodNumber1 = new BloodNumber;
    _bloodNumber1->Init();
    _bloodNumber1->SetBlood(pirce1);
    _bloodNumber1->SetPos(_info._pos.x + 20.f, _info._pos.y + 60.f);
    GET_SINGLE(ObjectManager)->Add(ITEM, _bloodNumber1);

    _bloodNumber2 = new BloodNumber;
    _bloodNumber2->Init();
    _bloodNumber2->SetBlood(pirce2);
    _bloodNumber2->SetPos(_info._pos.x, _info._pos.y + 60.f);
    GET_SINGLE(ObjectManager)->Add(ITEM, _bloodNumber2);

    _bloodNumber3 = new BloodNumber;
    _bloodNumber3->Init();
    _bloodNumber3->SetBlood(pirce3);
    _bloodNumber3->SetPos(_info._pos.x - 20.f, _info._pos.y + 60.f);
    GET_SINGLE(ObjectManager)->Add(ITEM, _bloodNumber3);

    _bloodCoin = new BloodCoin;
    _bloodCoin->Init();
    _bloodCoin->SetPos(_info._pos.x + 40.f, _info._pos.y + 60.f);
    _bloodCoin->SetSize(25.f, 25.f);
    GET_SINGLE(ObjectManager)->Add(ITEM, _bloodCoin);
}

void Item::Effect()
{
    Object* player = GET_SINGLE(ObjectManager)->GetObjectList(PLAYER)->front();
    Object* pet = GET_SINGLE(ObjectManager)->GetObjectList(PET)->front();

    switch (_itemType)
    {
    case ItemType::Egg :
        player->CalcHp(2);
        break;
    case ItemType::Power :
        static_cast<Player*>(player)->GetPowerUp() += 50;
        break;
    case ItemType::ShotGun:
        static_cast<Pet*>(pet)->SetGunType(GunType::ShotGun);
        static_cast<Player*>(player)->GetBulletCnt() = 6;
        break;
    case ItemType::Pury:
        static_cast<Player*>(player)->GetSpecial();
        break;
    }
}


