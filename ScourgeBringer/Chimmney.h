#pragma once
#include "Object.h"
#include <dwrite.h>

struct RankInfo
{
	wstring name;
	float totalTime;   // 초 단위 (TimeManager에서 쓰는 값)
	bool isNew = false;
};

class Chimmney :
    public Object
{
public:
	Chimmney();
	~Chimmney();

public:
	virtual void Init() override;
	virtual int  Update() override;
	virtual void Late_Update() override;
	virtual void Render(ID2D1HwndRenderTarget* _renderTarget) override;
	virtual void Release();

private:
	void OpenResult();
	wstring FormatTime(float totalTime);

	IDWriteFactory* _writeFactory = nullptr;
	IDWriteTextFormat* _textFormat = nullptr;

	bool _isCol = false;
	bool _endGame = false;

	vector<RankInfo> ranks;
};

