#pragma once

#include "Types.h"
#include "Defines.h"
#include "Enums.h"


#include <windows.h>
#include <vector>
#include <list>
#include <map>
#include <unordered_map>
#include <string>
#include <algorithm>

// c++ 20
#include <format> // 포멧을 쓰려면 프로젝트 속성 -> 언어 -> c++언어표준 -> c++20 선택
#include <filesystem>
namespace fs = std::filesystem;

extern HWND g_hWnd;

#include "InputManger.h"
#include "TimeManager.h"
#include "SceneManger.h"
#include "ResourceManager.h"
#include "ObjectManager.h"
#include "CollisionManager.h"
#include "Camera.h"

// 사운드
#include <MMSystem.h>
#include <dsound.h>
#pragma comment (lib, "winmm.lib")
#pragma comment (lib, "dsound.lib")

#include "SoundManager.h"
#include "Sound.h"

