//2.Four-In-A-Row (.h file)
#pragma once 

#include "BoardGame_Framework.h" 
#include <array> 
#include <memory>
#include <optional> 
#include <vector> 

class FourInARowBoard : public bgf::Board<char> { 
private: 
    static constexpr char BLANK = ' '; //An empty cell

public: 
    FourInARowBoard(); //An empty 6 rows x 7 columns board

    bool update_board(const bgf::Move<char>& move) override; //Places the symbol in the lowest empty row inside the chosen column
    bool is_win(const bgf::Player<char>& player) const override; //Checks for 4 matching symbols in a row horizontally, vertically, or diagonally
    bool is_draw(const bgf::Player<char>& player) const override; //Checks for a draw when all 42 cells are filled with no winner
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; //Returns currently available columns for a move
}; 

class FourInARowConsoleUI : public bgf::ConsoleUI<char> { 
public: 
    FourInARowConsoleUI(); 

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override; 
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override; //Reads column index (0 to 6) from a human player
}; 
