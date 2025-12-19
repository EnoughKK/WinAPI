#pragma once
#include "Object.h"

class ObjectManager
{                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 
	DECLARE_SINGLE(ObjectManager);

	~ObjectManager();

	void	Update();
	void	Late_Update();
	void	Render(ID2D1HwndRenderTarget* _renderTarget);
	void	Release();

public:
	void Update(OBJID eObjID);
	void Add(OBJID eObjID, Object* object);
	void Remove(OBJID eObjID, Object* object);
	void Clear(OBJID eObjID);
	void Clear();
	void ChangeSceneClear();
	

	const std::vector<Object*>* GetObjectList() { return _objectList; }
	const std::vector<Object*>* GetObjectList(OBJID eObjID) { return &_objectList[eObjID]; }

	Object* GetPlayer() { if (_objectList[PLAYER].empty()) return nullptr; return _objectList[PLAYER].front(); }
	void SetSPR(bool spr, float time) { _specialRender = spr; _specialTime = time; }

private:
	std::vector<Object*> _objectList[OBJ_END];

	float _shakeDelay = 0.f;
	float _shakeX = 0.f;
	float _shakeY = 0.f;

	bool _specialRender = false;
	float _specialTime = 0.f;
};