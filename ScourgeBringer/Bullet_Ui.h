#pragma once
#include "SpriteObject.h"
class Bullet_Ui : public SpriteObject
{
	using Super = SpriteObject;
public:
	Bullet_Ui();
	~Bullet_Ui();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

	void SetUsed(bool used) { _isUsed = used; }
private:
	void CreateSprite();

private:
	bool _isUsed = false;
};

