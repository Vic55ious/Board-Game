#ifndef UNICODE
#define UNICODE
#endif
#ifndef _UNICODE
#define _UNICODE
#endif

#include "Theme.h"
#include "GameRegistry.h"

#include <commctrl.h>
#include <algorithm>
#include <cstdlib>
#include <cwchar>
#include <cwctype>
#include <memory>
#include <string>
#include <vector>

enum class Screen
{
    SETUP,
    GAME_HUB,
    GAME_ARENA
};

enum
{
    ID_EDIT_P1 = 1001,
    ID_EDIT_P2,
    ID_COMBO_P1,
    ID_COMBO_P2,
    AI_TIMER = 2001
};

struct GameCardInfo
{
    std::wstring title;
    std::wstring grid;
    std::wstring rule;
};

static const std::vector<GameCardInfo> g_games =
{
    {L"SUS", L"3 x 3", L"Score S-U-S sequences"},
    {L"Four In A Row", L"6 x 7", L"Connect four pieces"},
    {L"5x5 Tic Tac Toe", L"5 x 5", L"Most three-lines wins"},
    {L"Word Tic Tac Toe", L"3 x 3", L"Build valid words"},
    {L"Misere Tic Tac Toe", L"3 x 3", L"Completing a line loses"},
    {L"Diamond Tic Tac Toe", L"7 x 7", L"Make a 3-line and 4-line"},
    {L"4x4 Tic Tac Toe", L"4 x 4", L"Slide pieces into place"},
    {L"Pyramid Tic Tac Toe", L"3 x 5", L"Play on the pyramid shape"},
    {L"Numerical Tic Tac Toe", L"3 x 3", L"Odd or even numbers sum to 15"},
    {L"Infinity Tic-Tac-Toe", L"3 x 3", L"Oldest mark disappears"},
    {L"Memory Tic Tac Toe", L"3 x 3", L"Placed marks stay hidden"}
};

static Screen g_screen = Screen::GAME_HUB;
static bool g_dark = false;
static int g_hover = -1;
static int g_hubScroll = 0;
static int g_selectedGame = -1;
static POINT g_lastMouse = {-1, -1};
static RECT g_toggleRect = {};
static RECT g_continueRect = {};
static RECT g_backSetupRect = {};
static RECT g_restartRect = {};
static RECT g_backMenuRect = {};
static std::vector<RECT> g_cardRects;
static std::vector<RECT> g_cellRects;
static std::shared_ptr<CharGameInstance> g_charGame;
static std::shared_ptr<IntGameInstance> g_intGame;
static bool g_wordLetterPending = false;
static int g_wordRow = -1;
static int g_wordCol = -1;
static int g_selectedSlideRow = -1;
static int g_selectedSlideCol = -1;
static int g_selectedNumber = -1;
static std::vector<RECT> g_numberRects;
static std::vector<int> g_numberValues;
static SetupChoice g_setupFirst;
static SetupChoice g_setupSecond;

static HWND g_editP1 = nullptr;
static HWND g_editP2 = nullptr;
static HWND g_comboP1 = nullptr;
static HWND g_comboP2 = nullptr;

static const Theme& CurrentTheme()
{
    return g_dark ? DarkTheme : LightTheme;
}

static void FillRoundRect(HDC dc, LPCRECT rect, const Theme& theme, COLORREF fill, COLORREF border,
                          int radius = 12)
{
    HBRUSH brush = CreateSolidBrush(fill);
    HPEN pen = CreatePen(PS_SOLID, 1, border);
    HGDIOBJ oldBrush = SelectObject(dc, brush);
    HGDIOBJ oldPen = SelectObject(dc, pen);
    RoundRect(dc, rect->left, rect->top, rect->right, rect->bottom, radius, radius);
    SelectObject(dc, oldBrush);
    SelectObject(dc, oldPen);
    DeleteObject(brush);
    DeleteObject(pen);
}

static HFONT CreateUiFont(int size, bool bold)
{
    return CreateFontW(size, 0, 0, 0, bold ? FW_BOLD : FW_NORMAL, FALSE, FALSE, FALSE,
                       DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                       DEFAULT_QUALITY, DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
}

static void DrawTextInRect(HDC dc, LPCRECT rect, LPCWSTR text, UINT format,
                           const Theme& theme, COLORREF color, int size, bool bold)
{
    HFONT font = CreateUiFont(-size, bold);
    HGDIOBJ oldFont = SelectObject(dc, font);
    SetBkMode(dc, TRANSPARENT);
    SetTextColor(dc, color);
    DrawTextW(dc, text, -1, const_cast<LPRECT>(rect), format);
    SelectObject(dc, oldFont);
    DeleteObject(font);
}

static void DrawHeader(HDC dc, const RECT& client, const Theme& theme)
{
    RECT titleRect = {32, 18, client.right / 2, 68};
    DrawTextInRect(dc, &titleRect, L"Tic-Tac-Toe Verse", DT_LEFT | DT_VCENTER | DT_SINGLELINE,
                   theme, theme.text, 24, true);

    g_toggleRect = {client.right - 150, 20, client.right - 32, 52};
    FillRoundRect(dc, &g_toggleRect, theme, g_dark ? theme.player1 : RGB(226, 232, 240),
                  g_dark ? theme.player1 : RGB(203, 213, 225), 16);

    const int knobX = g_dark ? g_toggleRect.right - 29 : g_toggleRect.left + 5;
    RECT knob = {knobX, g_toggleRect.top + 5, knobX + 22, g_toggleRect.bottom - 5};
    HBRUSH knobBrush = CreateSolidBrush(g_dark ? theme.accent : theme.card);
    HGDIOBJ oldBrush = SelectObject(dc, knobBrush);
    Ellipse(dc, knob.left, knob.top, knob.right, knob.bottom);
    SelectObject(dc, oldBrush);
    DeleteObject(knobBrush);

    RECT labelRect = {g_toggleRect.left - 82, g_toggleRect.top, g_toggleRect.left - 6, g_toggleRect.bottom};
    DrawTextInRect(dc, &labelRect, g_dark ? L"Dark" : L"Light",
                   DT_RIGHT | DT_VCENTER | DT_SINGLELINE, theme, theme.textMuted, 14, true);
}

static void PositionSetupControls(const RECT& client)
{
    int cardWidth = 620;
    int cardHeight = 360;
    int cardLeft = (client.right - cardWidth) / 2;
    int cardTop = 96 + ((client.bottom - 96 - cardHeight) / 2);

    MoveWindow(g_editP1, cardLeft + 230, cardTop + 92, 330, 34, TRUE);
    MoveWindow(g_comboP1, cardLeft + 230, cardTop + 135, 330, 200, TRUE);
    MoveWindow(g_editP2, cardLeft + 230, cardTop + 205, 330, 34, TRUE);
    MoveWindow(g_comboP2, cardLeft + 230, cardTop + 248, 330, 200, TRUE);
}

static void DrawSetupScreen(HDC dc, const RECT& client)
{
    const Theme& theme = CurrentTheme();
    int cardWidth = 620;
    int cardHeight = 360;
    int cardLeft = (client.right - cardWidth) / 2;
    int cardTop = 96 + ((client.bottom - 96 - cardHeight) / 2);

    RECT card = {cardLeft, cardTop, cardLeft + cardWidth, cardTop + cardHeight};
    FillRoundRect(dc, &card, theme, theme.card, theme.border, 16);

    RECT title = {card.left + 40, card.top + 20, card.right - 40, card.top + 68};
    std::wstring titleText = L"Player Setup";
    if (g_selectedGame >= 0 && g_selectedGame < static_cast<int>(g_games.size()))
    {
        titleText += L" - " + g_games[g_selectedGame].title;
    }
    DrawTextInRect(dc, &title, titleText.c_str(), DT_LEFT | DT_VCENTER | DT_SINGLELINE,
                   theme, theme.text, 22, true);

    g_backSetupRect = {card.left + 40, card.top + 8, card.left + 210, card.top + 34};
    bool backHover = PtInRect(&g_backSetupRect, g_lastMouse);
    DrawTextInRect(dc, &g_backSetupRect, L"<- Back to Games",
                   DT_LEFT | DT_VCENTER | DT_SINGLELINE, theme,
                   backHover ? theme.button : theme.textMuted, 13, true);

    RECT p1Label = {card.left + 40, card.top + 92, card.left + 210, card.top + 126};
    RECT p2Label = {card.left + 40, card.top + 205, card.left + 210, card.top + 239};
    DrawTextInRect(dc, &p1Label, L"Player 1", DT_LEFT | DT_VCENTER | DT_SINGLELINE,
                   theme, theme.player1, 16, true);
    DrawTextInRect(dc, &p2Label, L"Player 2", DT_LEFT | DT_VCENTER | DT_SINGLELINE,
                   theme, theme.player2, 16, true);

    g_continueRect = {card.right - 270, card.bottom - 58, card.right - 40, card.bottom - 18};
    bool hover = PtInRect(&g_continueRect, g_lastMouse);
    FillRoundRect(dc, &g_continueRect, theme, hover ? theme.buttonHover : theme.button,
                  hover ? theme.buttonHover : theme.button, 10);
    DrawTextInRect(dc, &g_continueRect, L"Start Game ->",
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE, theme, RGB(255, 255, 255), 15, true);
}

static void DrawIcon(HDC dc, LPCRECT rect, int gameIndex, const Theme& theme)
{
    int cx = rect->left + (rect->right - rect->left) / 2;
    int cy = rect->top + (rect->bottom - rect->top) / 2;
    int size = 34;
    HBRUSH brush1 = CreateSolidBrush(theme.player1);
    HBRUSH brush2 = CreateSolidBrush(theme.player2);
    HGDIOBJ oldBrush = SelectObject(dc, brush1);

    if (gameIndex == 1)
    {
        for (int c = 0; c < 4; ++c)
        {
            RECT r = {cx - 42 + c * 21, cy - 12 + c % 2 * 8, cx - 25 + c * 21, cy + 5 + c % 2 * 8};
            FillRect(dc, &r, (c % 2 == 0) ? brush1 : brush2);
        }
    }
    else if (gameIndex == 6)
    {
        for (int r = 0; r < 3; ++r)
        {
            for (int c = 0; c < 3; ++c)
            {
                RECT cell = {cx - 36 + c * 24, cy - 36 + r * 24, cx - 14 + c * 24, cy - 14 + r * 24};
                FillRect(dc, &cell, ((r + c) % 2 == 0) ? brush1 : brush2);
            }
        }
    }
    else
    {
        SelectObject(dc, brush1);
        Ellipse(dc, cx - size, cy - size, cx - 2, cy - 2);
        SelectObject(dc, brush2);
        Ellipse(dc, cx + 2, cy - size, cx + size, cy - 2);
        Ellipse(dc, cx - size, cy + 2, cx - 2, cy + size);
    }

    SelectObject(dc, oldBrush);
    DeleteObject(brush1);
    DeleteObject(brush2);
}

static void DrawHubScreen(HDC dc, const RECT& client)
{
    const Theme& theme = CurrentTheme();
    RECT title = {32, 82, client.right - 32, 118};
    DrawTextInRect(dc, &title, L"Choose a Game", DT_LEFT | DT_VCENTER | DT_SINGLELINE,
                   theme, theme.text, 20, true);

    g_backSetupRect = {};

    HPEN linePen = CreatePen(PS_SOLID, 1, theme.border);
    HGDIOBJ oldPen = SelectObject(dc, linePen);
    MoveToEx(dc, 32, 158, nullptr);
    LineTo(dc, client.right - 32, 158);
    SelectObject(dc, oldPen);
    DeleteObject(linePen);

    g_cardRects.clear();
    int left = 32;
    int right = client.right - 32;
    int gap = 18;
    int cardWidth = (right - left - 2 * gap) / 3;
    int cardHeight = 150;
    int top = 178 - g_hubScroll;

    for (size_t i = 0; i < g_games.size(); ++i)
    {
        int col = static_cast<int>(i) % 3;
        int row = static_cast<int>(i) / 3;
        RECT card =
        {
            left + col * (cardWidth + gap),
            top + row * (cardHeight + gap),
            left + col * (cardWidth + gap) + cardWidth,
            top + row * (cardHeight + gap) + cardHeight
        };
        g_cardRects.push_back(card);

        if (card.bottom < 158 || card.top > client.bottom)
        {
            continue;
        }

        bool hover = PtInRect(&card, g_lastMouse);
        FillRoundRect(dc, &card, theme, hover ? theme.cellHover : theme.card,
                      hover ? theme.player1 : theme.border, 14);

        RECT iconRect = {card.left + 18, card.top + 18, card.left + 118, card.top + 118};
        FillRoundRect(dc, &iconRect, theme, theme.cell, theme.border, 12);
        DrawIcon(dc, &iconRect, static_cast<int>(i), theme);

        RECT titleRect = {card.left + 132, card.top + 18, card.right - 16, card.top + 48};
        DrawTextInRect(dc, &titleRect, g_games[i].title.c_str(),
                       DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS,
                       theme, theme.text, 16, true);

        RECT gridRect = {card.left + 132, card.top + 48, card.right - 16, card.top + 74};
        DrawTextInRect(dc, &gridRect, g_games[i].grid.c_str(),
                       DT_LEFT | DT_VCENTER | DT_SINGLELINE,
                       theme, theme.textMuted, 13, false);

        RECT ruleRect = {card.left + 132, card.top + 78, card.right - 16, card.bottom - 16};
        DrawTextInRect(dc, &ruleRect, g_games[i].rule.c_str(),
                       DT_LEFT | DT_TOP | DT_WORDBREAK,
                       theme, theme.textMuted, 13, false);
    }
}

static std::wstring Utf8ToWide(const std::string& text)
{
    if (text.empty())
    {
        return std::wstring();
    }
    int size = MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, nullptr, 0);
    std::wstring result(static_cast<size_t>(size > 0 ? size : 0), L'\0');
    if (size > 0)
    {
        MultiByteToWideChar(CP_UTF8, 0, text.c_str(), -1, &result[0], size);
        result.pop_back();
    }
    return result;
}

static std::wstring WideFromEdit(HWND edit)
{
    int length = GetWindowTextLengthW(edit);
    std::wstring text(static_cast<size_t>(length + 1), L'\0');
    GetWindowTextW(edit, &text[0], length + 1);
    text.resize(static_cast<size_t>(length));
    return text;
}

static SetupChoice ReadSetupChoice(HWND edit, HWND combo)
{
    SetupChoice choice;
    choice.name = WideFromEdit(edit);
    int selected = static_cast<int>(SendMessageW(combo, CB_GETCURSEL, 0, 0));
    wchar_t selectedText[64] = {};
    if (selected >= 0)
    {
        SendMessageW(combo, CB_GETLBTEXT, selected, reinterpret_cast<LPARAM>(selectedText));
    }
    if (_wcsicmp(selectedText, L"Random AI") == 0)
    {
        choice.type = SetupPlayerType::RANDOM;
    }
    else if (_wcsicmp(selectedText, L"Smart AI") == 0)
    {
        choice.type = SetupPlayerType::SMART;
    }
    else
    {
        choice.type = SetupPlayerType::HUMAN;
    }
    return choice;
}

static std::wstring CompactGameTitle(const std::wstring& title)
{
    std::wstring compact;
    compact.reserve(title.size());
    for (wchar_t c : title)
    {
        if (c != L' ' && c != L'-')
        {
            compact.push_back(static_cast<wchar_t>(towlower(c)));
        }
    }
    return compact;
}

static void PopulateSetupCombos(HWND combo1, HWND combo2)
{
    SendMessageW(combo1, CB_RESETCONTENT, 0, 0);
    SendMessageW(combo2, CB_RESETCONTENT, 0, 0);

    bool hasSmartAI = false;
    if (g_selectedGame >= 0 && g_selectedGame < static_cast<int>(g_games.size()))
    {
        const std::wstring& title = g_games[g_selectedGame].title;
        const RegisteredCharGame* charGame = nullptr;
        const RegisteredIntGame* intGame = nullptr;
        for (const auto& game : g_games)
        {
            if (CompactGameTitle(game.title) == CompactGameTitle(title))
            {
                charGame = FindRegisteredCharGame(game.title);
                intGame = FindRegisteredIntGame(game.title);
                break;
            }
        }
        if (charGame)
        {
            hasSmartAI = charGame->hasSmartAI;
        }
        else if (intGame)
        {
            hasSmartAI = intGame->hasSmartAI;
        }
    }

    SendMessageW(combo1, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Human"));
    SendMessageW(combo2, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Human"));
    SendMessageW(combo1, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Random AI"));
    SendMessageW(combo2, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Random AI"));
    if (hasSmartAI)
    {
        SendMessageW(combo1, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Smart AI"));
        SendMessageW(combo2, CB_ADDSTRING, 0, reinterpret_cast<LPARAM>(L"Smart AI"));
    }
    SendMessageW(combo1, CB_SETCURSEL, 0, 0);
    SendMessageW(combo2, CB_SETCURSEL, 0, 0);
}

static void SwitchScreen(HWND hwnd, Screen screen);

static void EnterSetup(HWND hwnd)
{
    PopulateSetupCombos(g_comboP1, g_comboP2);
    SwitchScreen(hwnd, Screen::SETUP);
}

static int CountSus(const std::vector<std::vector<char>>& board)
{
    int count = 0;
    for (int i = 0; i < 3; ++i)
    {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') ++count;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') ++count;
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') ++count;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') ++count;
    return count;
}

static void ScheduleAiTurn(HWND hwnd)
{
    if (g_intGame)
    {
        if (g_intGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
            g_intGame->engine->get_current_player().get_type() != bgf::PlayerType::HUMAN)
        {
            SetTimer(hwnd, AI_TIMER, 250, nullptr);
        }
        return;
    }
    if (!g_charGame || g_charGame->engine->get_status() != bgf::GameStatus::IN_PROGRESS)
    {
        return;
    }
    if (g_charGame->engine->get_current_player().get_type() != bgf::PlayerType::HUMAN)
    {
        SetTimer(hwnd, AI_TIMER, 250, nullptr);
    }
}

static void RestartCurrentGame(HWND hwnd)
{
    if (g_selectedGame < 0 || g_selectedGame >= static_cast<int>(g_games.size()))
    {
        return;
    }
    const RegisteredCharGame* registered =
        FindRegisteredCharGame(g_games[g_selectedGame].title);
    const RegisteredIntGame* intRegistered =
        FindRegisteredIntGame(g_games[g_selectedGame].title);
    if (!registered && !intRegistered)
    {
        return;
    }
    g_charGame.reset();
    g_intGame.reset();
    g_wordLetterPending = false;
    g_selectedSlideRow = -1;
    g_selectedSlideCol = -1;
    g_selectedNumber = -1;
    if (intRegistered)
    {
        IntGameInstance instance = intRegistered->factory(g_setupFirst, g_setupSecond);
        g_intGame = std::make_shared<IntGameInstance>(instance);
    }
    else
    {
        CharGameInstance instance = registered->factory(g_setupFirst, g_setupSecond);
        g_charGame = std::make_shared<CharGameInstance>(instance);
    }
    KillTimer(hwnd, AI_TIMER);
    ScheduleAiTurn(hwnd);
    InvalidateRect(hwnd, nullptr, TRUE);
}

static void DrawArenaScreen(HDC dc, const RECT& client)
{
    const Theme& theme = CurrentTheme();
    int sidebarWidth = client.right * 27 / 100;
    if (sidebarWidth < 230)
    {
        sidebarWidth = 230;
    }

    RECT sidebar = {32, 82, 32 + sidebarWidth, client.bottom - 32};
    FillRoundRect(dc, &sidebar, theme, theme.card, theme.border, 14);

    RECT gameTitle = {sidebar.left + 18, sidebar.top + 16, sidebar.right - 18, sidebar.top + 52};
    std::wstring title = g_intGame ? g_intGame->info.title :
                         g_charGame ? g_charGame->info.title : L"Game Arena";
    DrawTextInRect(dc, &gameTitle, title.c_str(), DT_LEFT | DT_VCENTER | DT_SINGLELINE,
                   theme, theme.text, 18, true);

    RECT hint = {sidebar.left + 18, sidebar.top + 52, sidebar.right - 18, sidebar.top + 92};
    std::wstring rule = g_intGame ? g_intGame->info.rule :
                        g_charGame ? g_charGame->info.rule : L"Choose a game from the hub";
    DrawTextInRect(dc, &hint, rule.c_str(), DT_LEFT | DT_TOP | DT_WORDBREAK,
                   theme, theme.textMuted, 13, false);

    RECT p1Card = {sidebar.left + 18, sidebar.top + 104, sidebar.right - 18, sidebar.top + 154};
    RECT p2Card = {sidebar.left + 18, sidebar.top + 162, sidebar.right - 18, sidebar.top + 212};
    bool p1Active = false;
    bool p2Active = false;
    std::wstring p1Text = L"Player 1";
    std::wstring p2Text = L"Player 2";
    if (g_intGame)
    {
        p1Text = Utf8ToWide(g_intGame->players[0]->get_name()) + L"  Odd";
        p2Text = Utf8ToWide(g_intGame->players[1]->get_name()) + L"  Even";
        p1Active = g_intGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                   g_intGame->engine->get_current_player().get_symbol() == 1;
        p2Active = g_intGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                   g_intGame->engine->get_current_player().get_symbol() == 2;
    }
    else if (g_charGame)
    {
        p1Active = g_charGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                   g_charGame->engine->get_current_player().get_symbol() ==
                   g_charGame->players[0]->get_symbol();
        p2Active = g_charGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                   g_charGame->engine->get_current_player().get_symbol() ==
                   g_charGame->players[1]->get_symbol();

        p1Text = Utf8ToWide(g_charGame->players[0]->get_name()) + L"  " +
                 wchar_t(g_charGame->players[0]->get_symbol());
        p2Text = Utf8ToWide(g_charGame->players[1]->get_name()) + L"  " +
                 wchar_t(g_charGame->players[1]->get_symbol());
    }
    FillRoundRect(dc, &p1Card, theme, p1Active ? theme.cellHover : theme.card,
                  p1Active ? theme.player1 : theme.border, 10);
    FillRoundRect(dc, &p2Card, theme, p2Active ? theme.cellHover : theme.card,
                  p2Active ? theme.player2 : theme.border, 10);
    DrawTextInRect(dc, &p1Card, p1Text.c_str(), DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                   theme, theme.player1, 13, true);
    DrawTextInRect(dc, &p2Card, p2Text.c_str(), DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                   theme, theme.player2, 13, true);

    RECT status = {sidebar.left + 18, sidebar.top + 224, sidebar.right - 18, sidebar.top + 292};
    FillRoundRect(dc, &status, theme, theme.window, theme.border, 10);
    std::wstring statusText = L"Game ready";
    if (g_wordLetterPending)
    {
        statusText = L"Press a letter A-Z";
    }
    else if (g_intGame)
    {
        if (g_intGame->engine->get_status() != bgf::GameStatus::IN_PROGRESS)
        {
            statusText = Utf8ToWide(g_intGame->engine->get_status_message());
        }
        else
        {
            const bgf::Player<int>& current = g_intGame->engine->get_current_player();
            statusText = current.get_type() == bgf::PlayerType::HUMAN
                ? Utf8ToWide(current.get_name()) + L"'s turn"
                : L"AI thinking...";
        }
    }
    else if (g_charGame)
    {
        if (g_charGame->engine->get_status() != bgf::GameStatus::IN_PROGRESS)
        {
            statusText = Utf8ToWide(g_charGame->engine->get_status_message());
        }
        else
        {
            const bgf::Player<char>& current = g_charGame->engine->get_current_player();
            if (current.get_type() != bgf::PlayerType::HUMAN)
            {
                statusText = L"AI thinking...";
            }
            else
            {
                statusText = Utf8ToWide(current.get_name()) + L"'s turn";
            }
        }
        if (g_charGame->info.title == L"SUS")
        {
            auto matrix = g_charGame->engine->get_board().get_display_matrix();
            statusText += L"\nS-U-S sequences: " + std::to_wstring(CountSus(matrix));
        }
    }
    std::wstring currentTitle = g_intGame ? g_intGame->info.title :
                                g_charGame ? g_charGame->info.title : L"";
    bool smartFallback = false;
    if (currentTitle == L"Numerical Tic-Tac-Toe" ||
        currentTitle == L"Infinity Tic-Tac-Toe" ||
        currentTitle == L"Memory Tic-Tac-Toe")
    {
        if (g_setupFirst.type == SetupPlayerType::SMART ||
            g_setupSecond.type == SetupPlayerType::SMART)
        {
            smartFallback = true;
        }
    }
    if (smartFallback)
    {
        statusText += L"\nSmart AI N/A for group games - using Random AI";
    }
    DrawTextInRect(dc, &status, statusText.c_str(),
                   DT_CENTER | DT_VCENTER | DT_WORDBREAK,
                   theme, theme.textMuted, 14, true);

    g_numberRects.clear();
    g_numberValues.clear();
    if (g_intGame)
    {
        int numberTop = status.bottom + 12;
        int numberLeft = sidebar.left + 18;
        int numberSize = 38;
        int gap = 8;
        int parity = g_intGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS
                     ? g_intGame->engine->get_current_player().get_symbol() : 0;

        std::vector<std::vector<int>> values =
            g_intGame->engine->get_board().get_display_matrix();
        for (int number = 1; number <= 9; ++number)
        {
            bool used = false;
            for (const auto& row : values)
            {
                for (int value : row)
                {
                    if (value == number) used = true;
                }
            }
            bool wrongParity = number % 2 != parity % 2;
            if (!used && !wrongParity)
            {
                int col = (number - 1) % 4;
                int row = (number - 1) / 4;
                RECT numberRect =
                {
                    numberLeft + col * (numberSize + gap),
                    numberTop + row * (numberSize + gap),
                    numberLeft + col * (numberSize + gap) + numberSize,
                    numberTop + row * (numberSize + gap) + numberSize
                };
                g_numberRects.push_back(numberRect);
                g_numberValues.push_back(number);
                bool hover = PtInRect(&numberRect, g_lastMouse);
                FillRoundRect(dc, &numberRect, theme,
                              hover ? theme.cellHover : theme.cell,
                              g_selectedNumber == number ? theme.player1 : theme.border, 8);
                DrawTextInRect(dc, &numberRect, std::to_wstring(number).c_str(),
                               DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                               theme, theme.text, 14, true);
            }
        }
    }

    g_restartRect = {sidebar.left + 18, sidebar.bottom - 118, sidebar.right - 18, sidebar.bottom - 78};
    g_backMenuRect = {sidebar.left + 18, sidebar.bottom - 68, sidebar.right - 18, sidebar.bottom - 28};
    FillRoundRect(dc, &g_restartRect, theme, theme.button, theme.button, 10);
    FillRoundRect(dc, &g_backMenuRect, theme, theme.card, theme.border, 10);
    DrawTextInRect(dc, &g_restartRect, L"New Game / Restart",
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE, theme, RGB(255, 255, 255), 14, true);
    DrawTextInRect(dc, &g_backMenuRect, L"Back to Main Menu",
                   DT_CENTER | DT_VCENTER | DT_SINGLELINE, theme, theme.text, 14, true);

    RECT boardArea = {sidebar.right + 24, 82, client.right - 32, client.bottom - 32};
    FillRoundRect(dc, &boardArea, theme, theme.card, theme.border, 14);

    int boardSize = std::min(boardArea.right - boardArea.left, boardArea.bottom - boardArea.top) - 60;
    if (boardSize < 120)
    {
        boardSize = 120;
    }

    int rows = g_intGame ? g_intGame->engine->get_board().get_rows() :
               g_charGame ? g_charGame->engine->get_board().get_rows() : 3;
    int cols = g_intGame ? g_intGame->engine->get_board().get_columns() :
               g_charGame ? g_charGame->engine->get_board().get_columns() : 3;
    g_cellRects.clear();

    int cellSize = std::min((boardSize - (cols - 1) * 6) / cols,
                            (boardSize - (rows - 1) * 6) / rows);
    int gridWidth = cols * cellSize + (cols - 1) * 6;
    int gridHeight = rows * cellSize + (rows - 1) * 6;
    int left = boardArea.left + (boardArea.right - boardArea.left - gridWidth) / 2;
    int top = boardArea.top + (boardArea.bottom - boardArea.top - gridHeight) / 2;

    std::vector<std::vector<char>> matrix;
    std::vector<std::vector<int>> intMatrix;
    if (g_intGame)
    {
        intMatrix = g_intGame->engine->get_board().get_display_matrix();
    }
    else if (g_charGame)
    {
        matrix = g_charGame->engine->get_board().get_display_matrix();
    }
    else
    {
        matrix.assign(rows, std::vector<char>(cols, ' '));
    }

    for (int r = 0; r < rows; ++r)
    {
        for (int c = 0; c < cols; ++c)
        {
            RECT cell =
            {
                left + c * (cellSize + 6),
                top + r * (cellSize + 6),
                left + c * (cellSize + 6) + cellSize,
                top + r * (cellSize + 6) + cellSize
            };
            g_cellRects.push_back(cell);
            bool playable = true;
            if (g_charGame && g_charGame->info.title == L"Diamond Tic-Tac-Toe")
            {
                playable = std::abs(r - 3) + std::abs(c - 3) <= 3;
            }
            if (g_charGame && g_charGame->info.title == L"Pyramid Tic-Tac-Toe")
            {
                playable = (r == 0 && c == 2) ||
                           (r == 1 && c >= 1 && c <= 3) ||
                           (r == 2);
            }
            if (!playable)
            {
                continue;
            }
            bool hover = PtInRect(&cell, g_lastMouse);
            bool disabled =
                (g_charGame && g_charGame->engine->get_status() != bgf::GameStatus::IN_PROGRESS) ||
                (g_intGame && g_intGame->engine->get_status() != bgf::GameStatus::IN_PROGRESS);
            FillRoundRect(dc, &cell, theme,
                          disabled ? theme.cellDisabled : (hover ? theme.cellHover : theme.cell),
                          (g_charGame &&
                           g_charGame->info.title == L"4x4 Tic-Tac-Toe" &&
                           g_selectedSlideRow == r && g_selectedSlideCol == c)
                              ? theme.player1 : theme.border, 10);
            if (!matrix.empty() && c < static_cast<int>(matrix[r].size()) &&
                matrix[r][c] != ' ')
            {
                wchar_t symbol = static_cast<wchar_t>(matrix[r][c]);
                wchar_t text[] = {symbol, L'\0'};
                COLORREF color = (symbol == 'X' || symbol == 'S') ? theme.player1 : theme.player2;
                DrawTextInRect(dc, &cell, text,
                               DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                               theme, color, std::max(18, cellSize / 2), true);
            }
            else if (!intMatrix.empty() && intMatrix[r][c] != 0)
            {
                std::wstring number = std::to_wstring(intMatrix[r][c]);
                DrawTextInRect(dc, &cell, number.c_str(),
                               DT_CENTER | DT_VCENTER | DT_SINGLELINE,
                               theme, theme.player1, std::max(18, cellSize / 2), true);
            }
        }
    }
}

static void PaintWindow(HWND hwnd)
{
    PAINTSTRUCT ps;
    HDC windowDc = BeginPaint(hwnd, &ps);
    RECT client;
    GetClientRect(hwnd, &client);

    HDC memoryDc = CreateCompatibleDC(windowDc);
    HBITMAP bitmap = CreateCompatibleBitmap(windowDc, client.right, client.bottom);
    HGDIOBJ oldBitmap = SelectObject(memoryDc, bitmap);

    const Theme& theme = CurrentTheme();
    HBRUSH background = CreateSolidBrush(theme.window);
    FillRect(memoryDc, &client, background);
    DeleteObject(background);

    DrawHeader(memoryDc, client, theme);
    if (g_screen == Screen::SETUP)
    {
        DrawSetupScreen(memoryDc, client);
    }
    else if (g_screen == Screen::GAME_HUB)
    {
        DrawHubScreen(memoryDc, client);
    }
    else
    {
        DrawArenaScreen(memoryDc, client);
    }

    BitBlt(windowDc, 0, 0, client.right, client.bottom, memoryDc, 0, 0, SRCCOPY);

    SelectObject(memoryDc, oldBitmap);
    DeleteObject(bitmap);
    DeleteDC(memoryDc);
    EndPaint(hwnd, &ps);
}

static void UpdateChildControls(HWND hwnd)
{
    bool setup = g_screen == Screen::SETUP;
    ShowWindow(g_editP1, setup ? SW_SHOW : SW_HIDE);
    ShowWindow(g_editP2, setup ? SW_SHOW : SW_HIDE);
    ShowWindow(g_comboP1, setup ? SW_SHOW : SW_HIDE);
    ShowWindow(g_comboP2, setup ? SW_SHOW : SW_HIDE);

    RECT client;
    GetClientRect(hwnd, &client);
    if (setup)
    {
        PositionSetupControls(client);
    }
}

static void SwitchScreen(HWND hwnd, Screen screen)
{
    g_screen = screen;
    g_hover = -1;
    g_hubScroll = 0;
    UpdateChildControls(hwnd);
    InvalidateRect(hwnd, nullptr, TRUE);
}

static bool InClickedRect(POINT point, const RECT& rect)
{
    return PtInRect(&rect, point) != FALSE;
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_CREATE:
    {
        wchar_t modulePath[MAX_PATH] = {};
        DWORD moduleLength = GetModuleFileNameW(nullptr, modulePath, MAX_PATH);
        if (moduleLength > 0)
        {
            wchar_t* lastSlash = wcsrchr(modulePath, L'\\');
            if (lastSlash)
            {
                *lastSlash = L'\0';
                wchar_t parentDirectory[MAX_PATH] = {};
                wcscpy_s(parentDirectory, MAX_PATH, modulePath);
                wchar_t* guiSlash = wcsrchr(parentDirectory, L'\\');
                if (guiSlash && _wcsicmp(guiSlash + 1, L"gui") == 0)
                {
                    *guiSlash = L'\0';
                    SetCurrentDirectoryW(parentDirectory);
                }
            }
        }
        g_editP1 = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                                   WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                   0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(ID_EDIT_P1),
                                   GetModuleHandleW(nullptr), nullptr);
        g_editP2 = CreateWindowExW(WS_EX_CLIENTEDGE, L"EDIT", L"",
                                   WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                                   0, 0, 0, 0, hwnd, reinterpret_cast<HMENU>(ID_EDIT_P2),
                                   GetModuleHandleW(nullptr), nullptr);
        g_comboP1 = CreateWindowExW(0, L"COMBOBOX", L"",
                                    WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
                                    0, 0, 330, 200, hwnd, reinterpret_cast<HMENU>(ID_COMBO_P1),
                                    GetModuleHandleW(nullptr), nullptr);
        g_comboP2 = CreateWindowExW(0, L"COMBOBOX", L"",
                                    WS_CHILD | WS_VISIBLE | CBS_DROPDOWNLIST,
                                    0, 0, 330, 200, hwnd, reinterpret_cast<HMENU>(ID_COMBO_P2),
                                    GetModuleHandleW(nullptr), nullptr);

        SendMessageW(g_comboP1, CB_SETITEMHEIGHT, -1, 34);
        SendMessageW(g_comboP2, CB_SETITEMHEIGHT, -1, 34);
        PopulateSetupCombos(g_comboP1, g_comboP2);
        UpdateChildControls(hwnd);
        return 0;
    }

    case WM_SIZE:
        UpdateChildControls(hwnd);
        InvalidateRect(hwnd, nullptr, TRUE);
        return 0;

    case WM_ERASEBKGND:
        return 1;

    case WM_PAINT:
        PaintWindow(hwnd);
        return 0;

    case WM_MOUSEMOVE:
    {
        g_lastMouse.x = static_cast<short>(LOWORD(lParam));
        g_lastMouse.y = static_cast<short>(HIWORD(lParam));

        TRACKMOUSEEVENT track = {};
        track.cbSize = sizeof(track);
        track.dwFlags = TME_LEAVE;
        track.hwndTrack = hwnd;
        TrackMouseEvent(&track);

        int oldHover = g_hover;
        g_hover = -1;
        if (g_screen == Screen::GAME_HUB)
        {
            for (size_t i = 0; i < g_cardRects.size(); ++i)
            {
                if (PtInRect(&g_cardRects[i], g_lastMouse))
                {
                    g_hover = static_cast<int>(i);
                    break;
                }
            }
        }
        if (oldHover != g_hover)
        {
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;
    }

    case WM_MOUSELEAVE:
        g_hover = -1;
        InvalidateRect(hwnd, nullptr, FALSE);
        return 0;

    case WM_MOUSEWHEEL:
        if (g_screen == Screen::GAME_HUB)
        {
            int delta = GET_WHEEL_DELTA_WPARAM(wParam);
            g_hubScroll -= delta / 120 * 30;
            int maxScroll = 600;
            if (g_hubScroll < 0) g_hubScroll = 0;
            if (g_hubScroll > maxScroll) g_hubScroll = maxScroll;
            InvalidateRect(hwnd, nullptr, FALSE);
        }
        return 0;

    case WM_TIMER:
        if (wParam == AI_TIMER)
        {
            KillTimer(hwnd, AI_TIMER);
            if (g_intGame &&
                g_intGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                g_intGame->engine->get_current_player().get_type() != bgf::PlayerType::HUMAN)
            {
                g_intGame->engine->step_ai();
            }
            else if (g_charGame &&
                g_charGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                g_charGame->engine->get_current_player().get_type() != bgf::PlayerType::HUMAN)
            {
                if (!g_charGame->engine->step_ai())
                {
                    InvalidateRect(hwnd, nullptr, TRUE);
                    return 0;
                }
            }
            InvalidateRect(hwnd, nullptr, TRUE);
            ScheduleAiTurn(hwnd);
        }
        return 0;

    case WM_LBUTTONDOWN:
    {
        POINT point = {static_cast<short>(LOWORD(lParam)), static_cast<short>(HIWORD(lParam))};
        g_lastMouse = point;

        if (InClickedRect(point, g_toggleRect))
        {
            g_dark = !g_dark;
            InvalidateRect(hwnd, nullptr, TRUE);
            return 0;
        }

        if (g_screen == Screen::SETUP && InClickedRect(point, g_continueRect))
        {
            g_setupFirst = ReadSetupChoice(g_editP1, g_comboP1);
            g_setupSecond = ReadSetupChoice(g_editP2, g_comboP2);
            g_charGame.reset();
            g_intGame.reset();
            if (g_selectedGame >= 0 && g_selectedGame < static_cast<int>(g_games.size()))
            {
                const RegisteredIntGame* intRegistered =
                    FindRegisteredIntGame(g_games[g_selectedGame].title);
                if (intRegistered)
                {
                    IntGameInstance instance = intRegistered->factory(g_setupFirst, g_setupSecond);
                    g_intGame = std::make_shared<IntGameInstance>(instance);
                }
                const RegisteredCharGame* registered =
                    FindRegisteredCharGame(g_games[g_selectedGame].title);
                if (registered)
                {
                    CharGameInstance instance = registered->factory(g_setupFirst, g_setupSecond);
                    g_charGame = std::make_shared<CharGameInstance>(instance);
                }
            }
            SwitchScreen(hwnd, Screen::GAME_ARENA);
            if (g_intGame || g_charGame)
            {
                ScheduleAiTurn(hwnd);
            }
            return 0;
        }

        if (g_screen == Screen::SETUP && InClickedRect(point, g_backSetupRect))
        {
            SwitchScreen(hwnd, Screen::GAME_HUB);
            return 0;
        }

        if (g_screen == Screen::GAME_HUB)
        {
            for (size_t i = 0; i < g_cardRects.size(); ++i)
            {
                if (PtInRect(&g_cardRects[i], point))
                {
                    g_selectedGame = static_cast<int>(i);
                    g_charGame.reset();
                    g_intGame.reset();
                    g_wordLetterPending = false;
                    g_selectedSlideRow = -1;
                    g_selectedSlideCol = -1;
                    g_selectedNumber = -1;
                    EnterSetup(hwnd);
                    return 0;
                }
            }
        }

        if (g_screen == Screen::GAME_ARENA)
        {
            if (InClickedRect(point, g_backMenuRect))
            {
                KillTimer(hwnd, AI_TIMER);
                SwitchScreen(hwnd, Screen::GAME_HUB);
                return 0;
            }
            if (InClickedRect(point, g_restartRect))
            {
                RestartCurrentGame(hwnd);
                return 0;
            }

            if (g_intGame &&
                g_intGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                g_intGame->engine->get_current_player().get_type() == bgf::PlayerType::HUMAN)
            {
                for (size_t i = 0; i < g_numberRects.size(); ++i)
                {
                    if (PtInRect(&g_numberRects[i], point))
                    {
                        g_selectedNumber = g_numberValues[i];
                        InvalidateRect(hwnd, nullptr, TRUE);
                        return 0;
                    }
                }

                if (g_selectedNumber > 0)
                {
                    int cols = g_intGame->engine->get_board().get_columns();
                    for (int index = 0; index < 9; ++index)
                    {
                        if (index >= static_cast<int>(g_cellRects.size()))
                        {
                            break;
                        }
                        if (PtInRect(&g_cellRects[index], point))
                        {
                            int row = index / cols;
                            int col = index % cols;
                            bgf::Move<int> move(row, col, g_selectedNumber);
                            if (g_intGame->engine->submit_move(move))
                            {
                                g_selectedNumber = -1;
                                ScheduleAiTurn(hwnd);
                            }
                            InvalidateRect(hwnd, nullptr, TRUE);
                            return 0;
                        }
                    }
                }
            }

            if (g_charGame &&
                g_charGame->engine->get_status() == bgf::GameStatus::IN_PROGRESS &&
                g_charGame->engine->get_current_player().get_type() == bgf::PlayerType::HUMAN)
            {
                int rows = g_charGame->engine->get_board().get_rows();
                int cols = g_charGame->engine->get_board().get_columns();
                for (int index = 0; index < rows * cols; ++index)
                {
                    if (index >= static_cast<int>(g_cellRects.size()))
                    {
                        break;
                    }
                    if (PtInRect(&g_cellRects[index], point))
                    {
                        int row = index / cols;
                        int col = index % cols;
                        if (g_charGame->info.title == L"Diamond Tic-Tac-Toe" &&
                            std::abs(row - 3) + std::abs(col - 3) > 3)
                        {
                            return 0;
                        }
                        if (g_charGame->info.title == L"Pyramid Tic-Tac-Toe")
                        {
                            bool playable = (row == 0 && col == 2) ||
                                            (row == 1 && col >= 1 && col <= 3) ||
                                            (row == 2);
                            if (!playable)
                            {
                                return 0;
                            }
                        }
                        char symbol = g_charGame->engine->get_current_player().get_symbol();
                        auto matrix = g_charGame->engine->get_board().get_display_matrix();

                        if (g_charGame->info.title == L"Word Tic-Tac-Toe")
                        {
                            if (matrix[row][col] == ' ')
                            {
                                g_wordLetterPending = true;
                                g_wordRow = row;
                                g_wordCol = col;
                                InvalidateRect(hwnd, nullptr, TRUE);
                            }
                            return 0;
                        }

                        if (g_charGame->info.title == L"4x4 Tic-Tac-Toe")
                        {
                            if (g_selectedSlideRow < 0)
                            {
                                if (matrix[row][col] == symbol)
                                {
                                    g_selectedSlideRow = row;
                                    g_selectedSlideCol = col;
                                    InvalidateRect(hwnd, nullptr, TRUE);
                                }
                            }
                            else
                            {
                                if (std::abs(row - g_selectedSlideRow) +
                                    std::abs(col - g_selectedSlideCol) == 1 &&
                                    matrix[row][col] == '.')
                                {
                                    bgf::Move<char> move(row, col, symbol,
                                                         g_selectedSlideRow, g_selectedSlideCol);
                                    g_selectedSlideRow = -1;
                                    g_selectedSlideCol = -1;
                                    if (g_charGame->engine->submit_move(move))
                                    {
                                        ScheduleAiTurn(hwnd);
                                    }
                                }
                                else
                                {
                                    g_selectedSlideRow = -1;
                                    g_selectedSlideCol = -1;
                                }
                                InvalidateRect(hwnd, nullptr, TRUE);
                            }
                            return 0;
                        }

                        bgf::Move<char> move(row, col, symbol);
                        if (g_charGame->info.title == L"Four-in-a-Row")
                        {
                            move = bgf::Move<char>(0, col, symbol);
                        }
                        if (!g_charGame->engine->submit_move(move))
                        {
                            InvalidateRect(hwnd, nullptr, TRUE);
                        }
                        else
                        {
                            InvalidateRect(hwnd, nullptr, TRUE);
                            ScheduleAiTurn(hwnd);
                        }
                        return 0;
                    }
                }
            }
        }
        return 0;
    }

    case WM_CHAR:
        if (g_wordLetterPending && g_charGame &&
            g_charGame->info.title == L"Word Tic-Tac-Toe")
        {
            wchar_t letter = static_cast<wchar_t>(wParam);
            if (letter >= L'a' && letter <= L'z') letter = letter - L'a' + L'A';
            if (letter >= L'A' && letter <= L'Z')
            {
                char symbol = static_cast<char>(letter);
                bgf::Move<char> move(g_wordRow, g_wordCol, symbol);
                g_wordLetterPending = false;
                if (!g_charGame->engine->submit_move(move))
                {
                    g_wordLetterPending = false;
                }
                else
                {
                    ScheduleAiTurn(hwnd);
                }
                InvalidateRect(hwnd, nullptr, TRUE);
            }
        }
        return 0;

    case WM_CTLCOLORSTATIC:
    case WM_CTLCOLOREDIT:
    case WM_CTLCOLORLISTBOX:
    {
        HDC dc = reinterpret_cast<HDC>(wParam);
        const Theme& theme = CurrentTheme();
        SetBkColor(dc, theme.card);
        SetTextColor(dc, theme.text);
        static HBRUSH childBrush = nullptr;
        if (childBrush)
        {
            DeleteObject(childBrush);
        }
        childBrush = CreateSolidBrush(theme.card);
        return reinterpret_cast<LRESULT>(childBrush);
    }

    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;

    default:
        return DefWindowProcW(hwnd, message, wParam, lParam);
    }
}

static int RunApplication(HINSTANCE instance, int showCommand)
{
    INITCOMMONCONTROLSEX controls = {sizeof(INITCOMMONCONTROLSEX), ICC_STANDARD_CLASSES};
    InitCommonControlsEx(&controls);

    const wchar_t CLASS_NAME[] = L"TicTacToeVerseWindow";
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WndProc;
    wc.hInstance = instance;
    wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
    wc.hbrBackground = nullptr;
    wc.lpszClassName = CLASS_NAME;

    if (!RegisterClassExW(&wc))
    {
        return 0;
    }

    HWND window = CreateWindowExW(0, CLASS_NAME, L"Tic-Tac-Toe Verse",
                                  WS_OVERLAPPEDWINDOW,
                                  CW_USEDEFAULT, CW_USEDEFAULT, 1100, 720,
                                  nullptr, nullptr, instance, nullptr);
    if (!window)
    {
        return 0;
    }

    ShowWindow(window, showCommand);
    UpdateWindow(window);

    MSG message;
    while (GetMessageW(&message, nullptr, 0, 0) > 0)
    {
        TranslateMessage(&message);
        DispatchMessageW(&message);
    }

    return static_cast<int>(message.wParam);
}

int WINAPI WinMain(HINSTANCE instance, HINSTANCE previousInstance, LPSTR commandLine, int showCommand)
{
    (void)previousInstance;
    (void)commandLine;
    return RunApplication(instance, showCommand);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE previousInstance, LPWSTR commandLine, int showCommand)
{
    (void)previousInstance;
    (void)commandLine;
    return RunApplication(instance, showCommand);
}
