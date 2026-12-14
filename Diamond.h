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
    bool undo_move(const bgf::Move<char>& move) override; //Removes a mark from the board (the AI uses it to take back a tried move)
    std::unique_ptr<bgf::Board<char>> clone() const override; //Returns a private copy of the board (the AI tries moves on the copy, not on the real board)
};

class DiamondMinimaxPlayer : public bgf::Player<char> {
private:
    static constexpr int MAX_DEPTH = 4; //How many moves ahead the AI looks (searching until the game ends would take far too long on 25 cells)
    static constexpr int WIN_SCORE = 1000; //Score of a sure win (a sooner win scores higher)

    bgf::Player<char> opponent; //Stand-in for the other player, because is_win() needs a Player

    int count_runs(const std::vector<std::vector<char>>& matrix, char s) const; //Scores the lines of symbol s on the board (longer lines score more)
    int evaluate(const bgf::Board<char>& sim_board) const; //Scores an unfinished position: my lines minus the opponent's lines
    int minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const; //Minimax with alpha-beta pruning and a depth limit

public:
    DiamondMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override; //Picks the best move using minimax
};

class DiamondConsoleUI : public bgf::ConsoleUI<char> {
public:
    DiamondConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
