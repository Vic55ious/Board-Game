//1.SUS (.h file)
#pragma once 

#include "BoardGame_Framework.h"
#include <array> 
#include <memory> 
#include <optional> 
#include <vector> 

class SUSBoard : public bgf::Board<char> { 
private: 
    static constexpr char BLANK = ' '; //An empty cell
    int s_points = 0; //Score counter for the player with symbol 'S'
    int u_points = 0; //Score counter for the player with symbol 'U'

    int count_sus() const; //Counts current S-U-S sequences on the board without modifying state

public:
    SUSBoard(); 

    bool update_board(const bgf::Move<char>& move) override; //Applies the move and updates the board and scores
    bool is_win(const bgf::Player<char>& player) const override; //Checks whether the player won after 9 moves are completed
    bool is_draw(const bgf::Player<char>& player) const override; //Checks whether the game is a draw when scores are tied after 9 moves
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; //Returns all available empty moves
}; 

class SUSConsoleUI : public bgf::ConsoleUI<char> { 
public: 
    SUSConsoleUI(); 

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override; 
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override; 
};
