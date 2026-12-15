#include "GameRegistry.h"

#include "../SUS.h"
#include "../FourInARow.h"
#include "../5x5 Tic-Tac-Toe.h"
#include "../Misere.h"
#include "../Infinity.h"
#include "../Diamond.h"
#include "../FourByFour_Game.h"
#include "../Pyramid_Game.h"
#include "../Numerical.h"
#include "../Memory.h"
#include "../Word Tic-tac-toe.h"

#include <vector>
#include <cwctype>

static std::wstring CompactRegistryTitle(const std::wstring& title)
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

static std::wstring ToWide(const std::string& text)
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

static std::string ToUtf8(const std::wstring& text)
{
    if (text.empty())
    {
        return std::string();
    }
    int size = WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string result(static_cast<size_t>(size > 0 ? size : 0), '\0');
    if (size > 0)
    {
        WideCharToMultiByte(CP_UTF8, 0, text.c_str(), -1, &result[0], size, nullptr, nullptr);
        result.pop_back();
    }
    return result;
}

template <typename BoardType, typename SmartType>
static std::array<std::shared_ptr<bgf::Player<char>>, 2>
MakeCharPlayers(const SetupChoice& first, const SetupChoice& second, char symbol1, char symbol2)
{
    auto makePlayer = [](const SetupChoice& setup, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = ToUtf8(setup.name);
        if (name.empty())
        {
            name = (symbol == 'X') ? "Player X" : "Player O";
            if (symbol == 'S') name = "Player S";
            if (symbol == 'U') name = "Player U";
        }
        if (setup.type == SetupPlayerType::HUMAN)
        {
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        if (setup.type == SetupPlayerType::SMART)
        {
            return std::make_shared<SmartType>(name, symbol);
        }
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    };
    (void)sizeof(BoardType);
    return {makePlayer(first, symbol1), makePlayer(second, symbol2)};
}

static CharGameInstance MakeSus(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<SUSBoard>();
    auto players = MakeCharPlayers<SUSBoard, SUSSmartAIPlayer>(first, second, 'S', 'U');
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"SUS", L"3 x 3", L"Score S-U-S sequences"}};
}

static CharGameInstance MakeFourRow(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<FourInARowBoard>();
    auto players = MakeCharPlayers<FourInARowBoard, FourInARowSmartAIPlayer>(first, second, 'X', 'O');
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"Four-in-a-Row", L"6 x 7", L"Connect four pieces"}};
}

static CharGameInstance MakeFive(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<FiveByFiveBoard>();
    auto players = MakeCharPlayers<FiveByFiveBoard, FiveByFiveAIPlayer>(first, second, 'X', 'O');
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"5x5 Tic-Tac-Toe", L"5 x 5", L"Most three-lines wins"}};
}

static CharGameInstance MakeMisere(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<MisereBoard>();
    auto players = MakeCharPlayers<MisereBoard, MisereMinimaxPlayer>(first, second, 'X', 'O');
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"Misere Tic-Tac-Toe", L"3 x 3", L"Completing a line loses"}};
}

static CharGameInstance MakeInfinity(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<InfinityBoard>();
    auto makePlayer = [](const SetupChoice& setup, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = ToUtf8(setup.name);
        if (name.empty()) name = symbol == 'X' ? "Player X" : "Player O";
        if (setup.type == SetupPlayerType::HUMAN)
        {
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    };
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players =
    {makePlayer(first, 'X'), makePlayer(second, 'O')};
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"Infinity Tic-Tac-Toe", L"3 x 3", L"Oldest mark disappears"}};
}

static CharGameInstance MakeWord(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<WordBoard>();
    auto players = MakeCharPlayers<WordBoard, WordAIPlayer>(first, second, '1', '2');
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"Word Tic-Tac-Toe", L"3 x 3", L"Build valid words"}};
}

static CharGameInstance MakeDiamond(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<DiamondBoard>();
    auto players = MakeCharPlayers<DiamondBoard, DiamondMinimaxPlayer>(first, second, 'X', 'O');
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"Diamond Tic-Tac-Toe", L"7 x 7", L"Make a 3-line and 4-line"}};
}

static CharGameInstance MakeFourByFour(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<FourByFourBoard>();
    auto players = MakeCharPlayers<FourByFourBoard, FourByFourAIPlayer>(first, second, 'X', 'O');
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"4x4 Tic-Tac-Toe", L"4 x 4", L"Slide pieces into place"}};
}

static CharGameInstance MakePyramid(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<PyramidBoard>();
    auto players = MakeCharPlayers<PyramidBoard, PyramidAIPlayer>(first, second, 'X', 'O');
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"Pyramid Tic-Tac-Toe", L"3 x 5", L"Play on the pyramid shape"}};
}

static CharGameInstance MakeMemory(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<MemoryBoard>();
    auto makePlayer = [](const SetupChoice& setup, char symbol) -> std::shared_ptr<bgf::Player<char>>
    {
        std::string name = ToUtf8(setup.name);
        if (name.empty()) name = symbol == 'X' ? "Player X" : "Player O";
        if (setup.type == SetupPlayerType::RANDOM || setup.type == SetupPlayerType::SMART)
        {
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players =
    {makePlayer(first, 'X'), makePlayer(second, 'O')};
    return {std::make_shared<bgf::GameEngine<char>>(board, players), players,
            {L"Memory Tic-Tac-Toe", L"3 x 3", L"Placed marks stay hidden"}};
}

static IntGameInstance MakeNumerical(const SetupChoice& first, const SetupChoice& second)
{
    auto board = std::make_shared<NumericalBoard>();
    auto makePlayer = [](const SetupChoice& setup, int symbol) -> std::shared_ptr<bgf::Player<int>>
    {
        std::string name = ToUtf8(setup.name);
        if (name.empty()) name = symbol == 1 ? "Player 1 (Odd)" : "Player 2 (Even)";
        if (setup.type == SetupPlayerType::RANDOM || setup.type == SetupPlayerType::SMART)
        {
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        }
        return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
    };
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players =
    {makePlayer(first, 1), makePlayer(second, 2)};
    return {std::make_shared<bgf::GameEngine<int>>(board, players), players,
            {L"Numerical Tic-Tac-Toe", L"3 x 3", L"Odd or even numbers sum to 15"}};
}

static const std::vector<RegisteredCharGame>& Registry()
{
    static const std::vector<RegisteredCharGame> registry =
    {
        {{L"SUS", L"3 x 3", L"Score S-U-S sequences"}, MakeSus, true},
        {{L"Four-in-a-Row", L"6 x 7", L"Connect four pieces"}, MakeFourRow, true},
        {{L"5x5 Tic-Tac-Toe", L"5 x 5", L"Most three-lines wins"}, MakeFive, true},
        {{L"Word Tic-Tac-Toe", L"3 x 3", L"Build valid words"}, MakeWord, true},
        {{L"Misere Tic-Tac-Toe", L"3 x 3", L"Completing a line loses"}, MakeMisere, true},
        {{L"Diamond Tic-Tac-Toe", L"7 x 7", L"Make a 3-line and 4-line"}, MakeDiamond, true},
        {{L"4x4 Tic-Tac-Toe", L"4 x 4", L"Slide pieces into place"}, MakeFourByFour, true},
        {{L"Pyramid Tic-Tac-Toe", L"3 x 5", L"Play on the pyramid shape"}, MakePyramid, true},
        {{L"Infinity Tic-Tac-Toe", L"3 x 3", L"Oldest mark disappears"}, MakeInfinity, false},
        {{L"Memory Tic-Tac-Toe", L"3 x 3", L"Placed marks stay hidden"}, MakeMemory, false}
    };
    return registry;
}

static const std::vector<RegisteredIntGame>& IntRegistry()
{
    static const std::vector<RegisteredIntGame> registry =
    {
        {{L"Numerical Tic-Tac-Toe", L"3 x 3", L"Odd or even numbers sum to 15"}, MakeNumerical, false}
    };
    return registry;
}

const RegisteredCharGame* FindRegisteredCharGame(const std::wstring& title)
{
    std::wstring compactTitle = CompactRegistryTitle(title);
    for (const RegisteredCharGame& game : Registry())
    {
        if (CompactRegistryTitle(game.info.title) == compactTitle)
        {
            return &game;
        }
    }
    return nullptr;
}

const RegisteredIntGame* FindRegisteredIntGame(const std::wstring& title)
{
    std::wstring compactTitle = CompactRegistryTitle(title);
    for (const RegisteredIntGame& game : IntRegistry())
    {
        if (CompactRegistryTitle(game.info.title) == compactTitle)
        {
            return &game;
        }
    }
    return nullptr;
}
