#pragma once
#include "SpriteObject.h"
class Background : public SpriteObject
{
	using Super = SpriteObject;
public:
	Background();
	Background(const wstring& key);
	virtual ~Background();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;

private:
	wstring _key = L"Background_01";
};

