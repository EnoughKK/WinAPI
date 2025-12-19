#include "pch.h"
#include "SceneManger.h"
#include "Scene.h"
#include "DevScene.h"
#include "LobbyScene.h"
#include "StartScene.h"
#include "EditorScene.h"
#include "StageBoss.h"
#include "StoreScene.h"
#include "Stage_01.h"
#include "Stage_02.h"
#include "Stage_03.h"
#include "Stage_04.h"
#include "Stage_05.h"
#include "Stage_06.h"
#include "Stage_07.h"
#include "Stage_Hidden.h"

SceneManager::~SceneManager()
{
	Safe_Delete(_scene);
}

void SceneManager::Init()
{
	if (_scene)
		_scene->Init();
}

void SceneManager::Update()
{
	float deltaTime = GET_SINGLE(TimeManager)->GetDeltaTime();


	if (_stop)
	{
		_sumTime += deltaTime;

		GET_SINGLE(ObjectManager)->Update(Time);

		if (_sumTime > _stopTime)
		{
			_stop = false;
			_sumTime = 0.f;
			_stopTime = 0.f;
			_specialStop = false;
			GET_SINGLE(ObjectManager)->SetSPR(false, 0.f);
		}

		if (_specialStop)
		{
			GET_SINGLE(ObjectManager)->Update(PLAYER);
			GET_SINGLE(ObjectManager)->Update(SPECIAL_EFFECT);
		}
	}


	if (_scene && !_stop)
		_scene->Update();
}

void SceneManager::Late_Update()
{
	if (_scene)
		_scene->Late_Update();
}

void SceneManager::Render(ID2D1HwndRenderTarget* _renderTarget)
{
	if (_scene)
		_scene->Render(_renderTarget);
}

void SceneManager::Release()
{

	//if (_scene)
	//	_scene->Release();
}

void SceneManager::ChangeScene(SceneType sceneType)
{
	if (sceneType == _sceneType)
		return;

	Scene* newScene = nullptr;

	switch (sceneType)
	{
	case SceneType::DevScene:
		newScene = new DevScene();
		break;
	case SceneType::EditorScene:
		newScene = new EditorScene;
		break;
	case SceneType::StartScene:
		newScene = new StartScene();
		break;
	case SceneType::LobbyScene:
		newScene = new LobbyScene();
		break;
	case SceneType::StageBoss:
		newScene = new StageBoss();
		break;
	case SceneType::StageStore:
		newScene = new StoreScene();
		break;
	case SceneType::Stage_01:
		newScene = new Stage_01();
		break;
	case SceneType::Stage_02:
		newScene = new Stage_02();
		break;
	case SceneType::Stage_03:
		newScene = new Stage_03();
		break;
	case SceneType::Stage_04:
		newScene = new Stage_04();
		break;
	case SceneType::Stage_05:
		newScene = new Stage_05();
		break;
	case SceneType::Stage_06:
		newScene = new Stage_06();
		break;
	case SceneType::Stage_07:
		newScene = new Stage_07();
		break;
	case SceneType::Hidden:
		newScene = new Stage_Hidden();
		break;
	case SceneType::End:
		DestroyWindow(g_hWnd);
		return;
	default:
		break;
	}

	if (sceneType == SceneType::StartScene)
	{
		GET_SINGLE(ObjectManager)->Clear();
	}
	else
		GET_SINGLE(ObjectManager)->ChangeSceneClear();

	if (sceneType != SceneType::StartScene)
	{
		ChangeLocation endLoc = _scene->GetEndLocation();

		_clearMap[(int)_sceneType] = _scene->GetIsClear();

		switch (endLoc)
		{
		case ChangeLocation::UP:
			newScene->SetStartLocation(ChangeLocation::DOWN);
			break;
		case ChangeLocation::DOWN:
			newScene->SetStartLocation(ChangeLocation::UP);
			break;
		case ChangeLocation::LEFT:
			newScene->SetStartLocation(ChangeLocation::RIGHT);
			break;
		case ChangeLocation::RIGHT:
			newScene->SetStartLocation(ChangeLocation::LEFT);
			break;
		}
	}

	newScene->SetIsClear(_clearMap[(int)sceneType]);
	newScene->Init();

	Safe_Delete(_scene);

	_scene = newScene;
	_sceneType = sceneType;


}

void SceneManager::SetPlayerStart()
{
	
}
