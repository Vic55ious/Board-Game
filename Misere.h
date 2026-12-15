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
    bool undo_move(const bgf::Move<char>& move) override; //Removes a mark from the board (the AI uses it to take back a tried move)
    std::unique_ptr<bgf::Board<char>> clone() const override; //Returns a private copy of the board (the AI tries moves on the copy, not on the real board)
};

class MisereMinimaxPlayer : public bgf::Player<char> {
private:
    char opponent_symbol() const; //Returns the symbol of the other player
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const; //Scores a position by trying every possible continuation until the game ends

public:
    MisereMinimaxPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override; //Picks the best move using minimax
};

class MisereConsoleUI : public bgf::ConsoleUI<char> {
public:
    MisereConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
