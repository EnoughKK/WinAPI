#include "pch.h"
#include "StartScene.h"
#include "Background.h"
#include "Scourge.h"
#include "Bringer.h"
#include "SkyRock.h"
#include "RockRazer.h"
#include "RockEffect.h"
#include "TextButton.h"
#include "MousePoint.h"

StartScene::StartScene()
{
}

StartScene::~StartScene()
{
    GET_SINGLE(SoundManager)->Stop(L"TheScourgeBringer");
}

void StartScene::Init()
{
    Load_Resource();
    CreateSprite();
    SetBackground();

    Object* mousePoint = new MousePoint;
    mousePoint->Init();
    GET_SINGLE(ObjectManager)->Add(MOUSEPOINT, mousePoint);

    // ResourceManager에 사운드 등록
    GET_SINGLE(ResourceManager)->LoadSound(L"Fury", L"Sound\\Fury.wav", SoundType::BGM);
    GET_SINGLE(ResourceManager)->LoadSound(L"TheChimingTree", L"Sound\\TheChimingTree.wav", SoundType::BGM);
    GET_SINGLE(ResourceManager)->LoadSound(L"TheScourgeBringer", L"Sound\\TheScourgeBringer.wav", SoundType::BGM);
    GET_SINGLE(ResourceManager)->LoadSound(L"TheEntangledIngress", L"Sound\\TheEntangledIngress.wav", SoundType::BGM);
    GET_SINGLE(ResourceManager)->LoadSound(L"BodyBoulder", L"Sound\\BodyBoulder.wav", SoundType::BGM);
    GET_SINGLE(ResourceManager)->LoadSound(L"Bileranha", L"Sound\\Bileranha.wav", SoundType::BGM);
    GET_SINGLE(ResourceManager)->LoadSound(L"Attack1", L"Sound\\Attack1.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Attack2", L"Sound\\Attack2.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Attack3", L"Sound\\Attack3.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Jump", L"Sound\\Jump.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"DoubleJump", L"Sound\\DoubleJump.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Dash1", L"Sound\\Dash1.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Dash2", L"Sound\\Dash2.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Run", L"Sound\\Run.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Monster2", L"Sound\\Monster2.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"TreePotal", L"Sound\\TreePotal.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"PlayerSumon", L"Sound\\PlayerSumon.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"ButtonClick", L"Sound\\ButtonClick.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"ItemBuy", L"Sound\\ItemBuy.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"OpenDoor", L"Sound\\OpenDoor.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"RoundAttack1", L"Sound\\RoundAttack1.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"RockAttack1", L"Sound\\RockAttack1.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"MiddleAttack", L"Sound\\MiddleAttack.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"MiddleAttack", L"Sound\\Boss_Sumon.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Smash1", L"Sound\\Smash1.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Smash2", L"Sound\\Smash2.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Smash3", L"Sound\\Smash3.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Smash4", L"Sound\\Smash4.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"glock", L"Sound\\glock.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"shotgun", L"Sound\\shotgun.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Fast", L"Sound\\Fast.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Victory", L"Sound\\Victory.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Win", L"Sound\\Win.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Forest", L"Sound\\Forest.wav", SoundType::Effect);
    GET_SINGLE(ResourceManager)->LoadSound(L"Town", L"Sound\\Town.wav", SoundType::Effect);

    GET_SINGLE(SoundManager)->PlayBGM(L"TheScourgeBringer");

    //Sound* sound = GET_SINGLE(ResourceManager)->GetSound(L"TheScourgeBringer");
    //sound->Play(false);
}

void StartScene::Update()
{
    GET_SINGLE(ObjectManager)->Update();



}

void StartScene::Late_Update()
{
    GET_SINGLE(ObjectManager)->Late_Update();

}

void StartScene::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    GET_SINGLE(ObjectManager)->Render(_renderTarget);
}

void StartScene::Release()
{
}

void StartScene::Load_Resource()
{
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_2", L"Sprite\\Common\\common_2.png");
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_11", L"Sprite\\Common\\common_11.png");
    GET_SINGLE(ResourceManager)->LoadTexture(L"Common_0", L"Sprite\\Common\\common_0.png");
}

void StartScene::CreateSprite()
{
    Texture* tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_11");

    GET_SINGLE(ResourceManager)->CreateSprite(L"Background_01", tex, 480, 540, 480, 270); // 남색 배경

    tex = GET_SINGLE(ResourceManager)->GetTexture(L"Common_2");

    GET_SINGLE(ResourceManager)->CreateSprite(L"StartBack_01", tex, 0, 270, 480, 270);
    GET_SINGLE(ResourceManager)->CreateSprite(L"StartBack_02", tex, 0, 540, 480, 270);
    GET_SINGLE(ResourceManager)->CreateSprite(L"StartBack_03", tex, 0, 770, 480, 270);

    GET_SINGLE(ResourceManager)->CreateSprite(L"SkyRock", tex, 512, 352, 48, 96);
}

void StartScene::SetBackground()
{
    Object* background_01 = new Background;
    background_01->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, background_01);

    Object* rockeffect = new RockEffect;
    rockeffect->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, rockeffect);

    Object* skyrock = new SkyRock;
    skyrock->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, skyrock);

    Object* rockrazer = new RockRazer;
    rockrazer->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, rockrazer);

    Object* background_04 = new Background(L"StartBack_03");
    background_04->Init();
    background_04->SetPos(WINCX / 2, WINCY/2 + 100.f);
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, background_04);

    Object* background_03 = new Background(L"StartBack_02");
    background_03->Init();
    background_03->SetPos(WINCX / 2, WINCY / 2 + 100.f);
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, background_03);

    Object* background_02 = new Background(L"StartBack_01");
    background_02->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, background_02);

    Object* scourge = new Scourge;
    scourge->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, scourge);

    Object* bringer = new Bringer;
    bringer->Init();
    GET_SINGLE(ObjectManager)->Add(BACKGROUND, bringer);

    Object* startbutton = new TextButton(L"새로운 게임", SceneType::LobbyScene);
    startbutton->Init();
    GET_SINGLE(ObjectManager)->Add(BUTTON, startbutton);

    Object* mapbutton = new TextButton(L"맵 에디터", SceneType::EditorScene);
    mapbutton->Init();
    mapbutton->SetPos(190.f, 560.f);
    mapbutton->SetSize(180.f, 60.f);
    GET_SINGLE(ObjectManager)->Add(BUTTON, mapbutton);

    Object* escbutton = new TextButton(L"게임종료", SceneType::End);
    escbutton->Init();
    escbutton->SetPos(180.f, 620.f);
    escbutton->SetSize(160.f, 60.f);
    GET_SINGLE(ObjectManager)->Add(BUTTON, escbutton);
}
