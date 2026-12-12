#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class MisereBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' '; //An empty cell

public:
    MisereBoard();

    bool update_board(const bgf::Move<char>& move) override; //Applies a move and stores the symbol on the board
    bool is_win(const bgf::Player<char>& player) const override; //Always false, in Misere nobody wins by making a line
    bool is_lose(const bgf::Player<char>& player) const override; //Checks for a loss (the player completed 3 of his own symbols in a row, column, or diagonal)
    bool is_draw(const bgf::Player<char>& player) const override; //Checks for a draw when all 9 cells are filled and nobody lost
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; //Returns all available empty cells for a move
};

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisereConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
