#include "pch.h"
#include "Chimmney.h"
#include "TotalTime.h"
#include "RankingBoard.h"

Chimmney::Chimmney()
{
}

Chimmney::~Chimmney()
{
}

void Chimmney::Init()
{
    _info._pos = {WINCX - 300.f, WINCY - 180.f};
    _info._size = { 300.f, 50.f };

    DWriteCreateFactory(
        DWRITE_FACTORY_TYPE_SHARED,
        __uuidof(IDWriteFactory),
        reinterpret_cast<IUnknown**>(&_writeFactory)
    );

    _writeFactory->CreateTextFormat(
        L"Segoe UI",                 // 폰트 이름
        nullptr,
        DWRITE_FONT_WEIGHT_NORMAL,
        DWRITE_FONT_STYLE_NORMAL,
        DWRITE_FONT_STRETCH_NORMAL,
        36.0f,                       // 폰트 크기
        L"en-US",
        &_textFormat
    );

    ranks.push_back({ L"유준환", 800.f, false });
    ranks.push_back({ L"김대성", 400.f, false });
    ranks.push_back({ L"권지현", 600.f, false });
    ranks.push_back({ L"이창준", 200.f, false });
}

int Chimmney::Update()
{
    Object* player = GET_SINGLE(ObjectManager)->GetPlayer();

    if (GET_SINGLE(CollisionManager)->OnlyCheck(player, this))
    {
        _isCol = true;

        if (GET_SINGLE(InputManager)->GetButtonDown(KeyType::LeftMouse))
        {
            if (!GET_SINGLE(TimeManager)->GetStart())
            {
                GET_SINGLE(TimeManager)->SetStart(true);

                Object* totalTime = new TotalTime;
                totalTime->Init();
                GET_SINGLE(ObjectManager)->Add(Time, totalTime);

                //GET_SINGLE(SoundManager)->PlayBGM(L"Fast");
            }
            else
            {

                Object* rankingBoard = new RankingBoard;
                rankingBoard->SetPos(410.f, 380.f);
                rankingBoard->Init();
                GET_SINGLE(ObjectManager)->Add(BACKGROUND, rankingBoard);

                GET_SINGLE(TimeManager)->SetStart(false);
                _endGame = true;
                ranks.push_back({ L"김성윤", GET_SINGLE(TimeManager)->GetTotalTime(), true});

                sort(ranks.begin(), ranks.end(),
                    [](const RankInfo& a, const RankInfo& b)
                    {
                        return a.totalTime < b.totalTime;
                    });

                if (ranks.size() > 5)
                    ranks.resize(5);
                GET_SINGLE(SoundManager)->PlayBGM(L"Victory");
            }
        }
    }
    else
        _isCol = false;

    return OBJ_NOEVENT;
}

void Chimmney::Late_Update()
{
}

void Chimmney::Render(ID2D1HwndRenderTarget* _renderTarget)
{
    // 결과창
    if (_endGame)
    {
        ID2D1SolidColorBrush* textBrush = nullptr;
        _renderTarget->CreateSolidColorBrush(
            D2D1::ColorF(D2D1::ColorF::White),
            &textBrush
        );

        D2D1_RECT_F layoutRect = D2D1::RectF(
            200, 200, WINCX - 200, WINCY - 200
        );

        wstring rankingText = L"Ranking Board\n\n";

        for (size_t i = 0; i < ranks.size(); ++i)
        {
            const RankInfo& r = ranks[i];

            rankingText += to_wstring(i + 1) + L". ";
            rankingText += r.name + L" ";
            rankingText += FormatTime(r.totalTime);

            if (r.isNew)
                rankingText += L"  NEW!";

            rankingText += L"\n";

        }

        _renderTarget->DrawText(
            rankingText.c_str(),
            static_cast<UINT32>(rankingText.size()),
            _textFormat,
            &layoutRect,
            textBrush
        );
    }

    if (_isCol && (!GET_SINGLE(TimeManager)->GetStart()) && !_endGame)
    {
        D2D1_RECT_F layoutRect = D2D1::RectF(
            _info._pos.x - _info._size.cx / 2,
            _info._pos.y - _info._size.cy / 2 - 60.f,
            _info._pos.x + _info._size.cx / 2,
            _info._pos.y + _info._size.cy / 2 - 60.f
        );


        ID2D1SolidColorBrush* textBrush = nullptr;
        _renderTarget->CreateSolidColorBrush(
            D2D1::ColorF(D2D1::ColorF::Red),
            &textBrush
        );

        wstring _text = L"타임어택 시작";

        _renderTarget->DrawText(
            _text.c_str(),
            static_cast<UINT32>(_text.size()),
            _textFormat,
            &layoutRect,
            textBrush,
            D2D1_DRAW_TEXT_OPTIONS_NONE,
            DWRITE_MEASURING_MODE_NATURAL
        );

        if (textBrush) textBrush->Release();
    }
    else if (GET_SINGLE(TimeManager)->GetTotalTime() > 10.f)
    {
        D2D1_RECT_F layoutRect = D2D1::RectF(
            _info._pos.x - _info._size.cx / 2,
            _info._pos.y - _info._size.cy / 2 - 60.f,
            _info._pos.x + _info._size.cx / 2,
            _info._pos.y + _info._size.cy / 2 - 60.f
        );


        ID2D1SolidColorBrush* textBrush = nullptr;
        _renderTarget->CreateSolidColorBrush(
            D2D1::ColorF(D2D1::ColorF::Red),
            &textBrush
        );

        wstring _text = L"타임어택 종료";

        _renderTarget->DrawText(
            _text.c_str(),
            static_cast<UINT32>(_text.size()),
            _textFormat,
            &layoutRect,
            textBrush,
            D2D1_DRAW_TEXT_OPTIONS_NONE,
            DWRITE_MEASURING_MODE_NATURAL
        );

        if (textBrush) textBrush->Release();

    }


}

void Chimmney::Release()
{
}

void Chimmney::OpenResult()
{
}

wstring Chimmney::FormatTime(float totalTime)
{
    int minutes = static_cast<int>(totalTime) / 60;
    int seconds = static_cast<int>(totalTime) % 60;
    int milliseconds = static_cast<int>((totalTime - (int)totalTime) * 100);

    wchar_t buffer[32];
    swprintf_s(buffer, L"%02d : %02d : %02d",
        minutes, seconds, milliseconds);
    return buffer;
}
