#include "pch.h"
#include "Game.h"
#include "Background.h"

using namespace std;

Game::Game()
{
}

Game::~Game()
{
	Release();
}

void Game::Init()
{
	// 렌더러
	D2D1CreateFactory(
		D2D1_FACTORY_TYPE_SINGLE_THREADED,
		&_factory
	);

	_factory->CreateHwndRenderTarget(
		D2D1::RenderTargetProperties(),
		D2D1::HwndRenderTargetProperties(
			g_hWnd,                            
			D2D1::SizeU(WINCX, WINCY),
			D2D1_PRESENT_OPTIONS_IMMEDIATELY
		),
		&_renderTarget
	);

	D2D1_SIZE_F size = _renderTarget->GetSize();

	// DrawTExt

	//DWriteCreateFactory(
	//	DWRITE_FACTORY_TYPE_SHARED,
	//	__uuidof(IDWriteFactory),
	//	reinterpret_cast<IUnknown**>(&_writeFactory)
	//);

	//_writeFactory->CreateTextFormat(
	//	L"Segoe UI",                // 폰트 이름
	//	nullptr,                     // 컬렉션 (nullptr이면 기본)
	//	DWRITE_FONT_WEIGHT_NORMAL,
	//	DWRITE_FONT_STYLE_NORMAL,
	//	DWRITE_FONT_STRETCH_NORMAL,
	//	24.0f,                       // 폰트 크기
	//	L"en-US",                     // 로캘
	//	&_textFormat
	//);


	// (Scene, Input, Time)Manager Init 함수 호출
	GET_SINGLE(TimeManager)->Init();
	GET_SINGLE(InputManager)->Init(g_hWnd);

	GET_SINGLE(ResourceManager)->Init(fs::path(L"C:\\Users\\SeongYun\\source\\winAPI\\winAPI개인폴\\ScourgeBringer\\Resources"));
	GET_SINGLE(ResourceManager)->SetRenderTarget(_renderTarget);
	GET_SINGLE(SoundManager)->Init(g_hWnd);
	GET_SINGLE(SceneManager)->ChangeScene(SceneType::StartScene);
}

void Game::Update()
{
	GET_SINGLE(TimeManager)->Update();
	GET_SINGLE(InputManager)->Update();
	GET_SINGLE(SceneManager)->Update();
	GET_SINGLE(Camera)->Update();
}

void Game::Late_Update()
{
	GET_SINGLE(SceneManager)->Late_Update();

}

void Game::Render()
{
	_renderTarget->BeginDraw();
	_renderTarget->Clear(D2D1::ColorF(D2D1::ColorF::Black));

	// 씬 렌더링
	GET_SINGLE(SceneManager)->Render(_renderTarget);

	_renderTarget->EndDraw();

	// fps 출력
	int64 fps = GET_SINGLE(TimeManager)->GetFps();

	TCHAR  m_szFPS[128];
	swprintf_s(m_szFPS, L"FPS : %d", fps);

	SetWindowText(g_hWnd, m_szFPS);

	// 텍스트 출력
	// 
	//// 브러쉬
	//ID2D1SolidColorBrush* _textBrush = nullptr;
	//_renderTarget->CreateSolidColorBrush(
	//	D2D1::ColorF(D2D1::ColorF::Black),
	//	&_textBrush
	//);

	//int64 fps = GET_SINGLE(TimeManager)->GetFps();
	//wstring str = std::format(L"FPS({0})", fps);

	//// 출력 위치와 크기 지정
	//D2D1_RECT_F layoutRect = D2D1::RectF(600.f, 10.f, 800.f, 50.f);

	//_backBuffer->DrawText(
	//	str.c_str(),
	//	static_cast<UINT32>(str.size()),
	//	_textFormat,
	//	&layoutRect,
	//	_textBrush
	//);

	

}

void Game::Release()
{
	if (_renderTarget) { _renderTarget->Release(); _renderTarget = nullptr; }
	if (_factory) { _factory->Release(); _factory = nullptr; }
	if (_textFormat) { _textFormat->Release(); _textFormat = nullptr; }
	if (_writeFactory) { _writeFactory->Release(); _writeFactory = nullptr; }

	GET_SINGLE(ObjectManager)->Clear();
}