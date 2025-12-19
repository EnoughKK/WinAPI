#pragma once

class Scene;

struct ID2D1HwndRenderTarget;

class SceneManager
{
	DECLARE_SINGLE(SceneManager)
	~SceneManager();

public:
	void Init();
	void Update();
	void Late_Update();
	void Render(ID2D1HwndRenderTarget* _renderTarget);
	void Release();

public:
	void ChangeScene(SceneType);
	Scene* GetScene() { return _scene; }

	void SetPlayerStart();
	void SetClear(SceneType type) { _clearMap[(int)type] = true; }

	void Stop(float time) { _stop = true; _stopTime = time; }
	void SpecialStop(float time) { _stop = true; _stopTime = time; _specialStop = true; }

	bool IsMapCleared(int index) { return _clearMap[index]; }
	
private:
	Scene* _scene;
	SceneType _sceneType = SceneType::None;

	bool _clearMap[20] = { false };

	bool  _stop = false;
	float _stopTime = 0.f;
	float _sumTime = 0.f;

	bool _specialStop = false;
};

