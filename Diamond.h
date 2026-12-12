#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class DiamondBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = '.'; //An empty cell inside the diamond
    static constexpr char OUTSIDE = ' '; //A cell outside the diamond (it can never be played)
    static constexpr int PLAYABLE_CELLS = 25; //Number of cells inside the diamond (1 + 3 + 5 + 7 + 5 + 3 + 1)
    static constexpr int DIR_ROW[4] = { 0, 1, 1, 1 }; //Row step of each direction: horizontal, vertical, diagonal, anti-diagonal
    static constexpr int DIR_COL[4] = { 1, 0, 1, -1 }; //Column step of each direction (same order as DIR_ROW)

    bool has_segment(char s, int length, int dir) const; //Checks if symbol s has 'length' consecutive cells in direction dir

public:
    DiamondBoard();

    static bool is_inside_diamond(int x, int y); //Checks if (x, y) is one of the 25 playable cells

    bool update_board(const bgf::Move<char>& move) override; //Applies a move and stores the symbol on the board
    bool is_win(const bgf::Player<char>& player) const override; //Checks for a win (a line of 3 and a line of 4 in different directions)
    bool is_draw(const bgf::Player<char>& player) const override; //Checks for a draw when all 25 cells are filled with no winner
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; //Returns all available empty cells for a move
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
