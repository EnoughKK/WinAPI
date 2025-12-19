#pragma once
#include "ResourceBase.h"

class Sprite;

typedef struct tagFilpBookInfo
{
	OBJ_SIZE size = {};					// 랜더 사이즈
	int start = 0;					// 시작 인덱스
	int end = 0;					// 끝 인덱스
	float duration = 1.0f;			// 재생시간
	bool loop = true;				// 반복재생 여부
}FLIPBOOK_INFO;

class FlipBook : public ResourceBase
{
public:
	FlipBook();
	virtual ~FlipBook();

public:
	void SetInfo(const FLIPBOOK_INFO& info) { _flipbookInfo = info; };
	const FLIPBOOK_INFO& GetInfo() { return _flipbookInfo; }
	void AddSprite(Sprite* sp) { _sprites.push_back(sp); }
	const vector<Sprite*>& GetSprite() { return _sprites; }

private:
	FLIPBOOK_INFO _flipbookInfo;
	vector<Sprite*> _sprites = {};
};

