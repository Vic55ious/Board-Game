#pragma once

#include "Theme.h"

#include <array>
#include <functional>
#include <memory>
#include <string>

enum class SetupPlayerType
{
    HUMAN,
    RANDOM,
    SMART
};

struct SetupChoice
{
    std::wstring name;
    SetupPlayerType type;
};

struct CharGameInfo
{
    std::wstring title;
    std::wstring grid;
    std::wstring rule;
};

struct CharGameInstance
{
    std::shared_ptr<bgf::GameEngine<char>> engine;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    CharGameInfo info;
};

struct IntGameInstance
{
    std::shared_ptr<bgf::GameEngine<int>> engine;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> players;
    CharGameInfo info;
};

using CharGameFactory = std::function<CharGameInstance(const SetupChoice&, const SetupChoice&)>;

struct RegisteredCharGame
{
    CharGameInfo info;
    CharGameFactory factory;
    bool hasSmartAI;
};

const RegisteredCharGame* FindRegisteredCharGame(const std::wstring& title);

using IntGameFactory = std::function<IntGameInstance(const SetupChoice&, const SetupChoice&)>;

struct RegisteredIntGame
{
    CharGameInfo info;
    IntGameFactory factory;
    bool hasSmartAI;
};

const RegisteredIntGame* FindRegisteredIntGame(const std::wstring& title);
