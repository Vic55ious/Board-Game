#pragma once 

#include "BoardGame_Framework.h"
#include <array> 
#include <memory> 
#include <optional> 
#include <vector> 

class MemoryBoard : public bgf::Board<char> {
private: 
    static constexpr char BLANK = ' '; //An empty cell
    static constexpr char HIDDEN = '?'; //The display symbol to hide X and O 

public: 
    MemoryBoard(); 

    bool update_board(const bgf::Move<char>& move) override; //Applies a move and stores the real X or O on the board
    bool is_win(const bgf::Player<char>& player) const override; //Checks for a win (3 matching symbols in a row, column, or diagonal)
    bool is_draw(const bgf::Player<char>& player) const override; //Checks for a draw when all 9 cells are filled with no winner
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; //Returns all available empty cells for a move
    std::vector<std::vector<char>> get_display_matrix() const override; //Returns a copy of the board with placed marks hidden for display
}; 

class MemoryConsoleUI : public bgf::ConsoleUI<char> { 
public: 
    MemoryConsoleUI(); 

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override; 
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override; 
}; 
