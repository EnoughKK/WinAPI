#include "pch.h"
#include "MonsterSpawner.h"
#include "Monster_Sumon.h"
#include "Bat.h"
#include "Octopus.h"
#include "Spore.h"
#include "Bee.h"

MonsterSpawner::MonsterSpawner()
{
}

MonsterSpawner::MonsterSpawner(MT monsterType) : _monsterType(monsterType)
{
}

MonsterSpawner::~MonsterSpawner()
{
}

void MonsterSpawner::Init()
{
    _info._size = { 0, 0 };

    Object* monster_Sumon = new Monster_Sumon;
    monster_Sumon->Init();
    monster_Sumon->SetPos(_info._pos.x, _info._pos.y);
    GET_SINGLE(ObjectManager)->Add(MONSTER, monster_Sumon);
}

int MonsterSpawner::Update()
{
    float deltaTIme = GET_SINGLE(TimeManager)->GetDeltaTime();

    _sumTime += deltaTIme;

    Object* mons = nullptr;

    if (_sumTime > 0.8)
    {
        switch (_monsterType)
        {
        case MT::Bat :
            mons = new Bat;
            mons->SetPos(_info._pos.x, _info._pos.y);
            mons->Init();
            GET_SINGLE(ObjectManager)->Add(MONSTER, mons);
            break;
        case MT::Spore:
            mons = new Spore;
            mons->SetPos(_info._pos.x, _info._pos.y);
            mons->Init();
            GET_SINGLE(ObjectManager)->Add(MONSTER, mons);
            break;
        case MT::Octopus:
            mons = new Octopus;
            mons->SetPos(_info._pos.x, _info._pos.y);
            mons->Init();
            GET_SINGLE(ObjectManager)->Add(MONSTER, mons);
            break;
        case MT::Bee:
            mons = new Bee;
            mons->SetPos(_info._pos.x, _info._pos.y);
            mons->Init();
            GET_SINGLE(ObjectManager)->Add(MONSTER, mons);
            break;
        default:
            break;
        }

        return OBJ_DEAD;
    }

    return OBJ_NOEVENT;
}

void MonsterSpawner::Late_Update()
{
}

void MonsterSpawner::Render(ID2D1HwndRenderTarget* _renderTarget)
{
}

void MonsterSpawner::Release()
{
}
