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
    std::vector<int> s_history; //Stores previous 'S' scores so undo_move can restore exact state
    std::vector<int> u_history; //Stores previous 'U' scores so undo_move can restore exact state

    int count_sus() const; //Helper function that counts current S-U-S sequences on the board without modifying state

    friend class SUSSmartAIPlayer; //Lets the Smart AI read s_points and u_points when it evaluates a simulated board

public: 
    SUSBoard(); 

    bool update_board(const bgf::Move<char>& move) override; //Applies the move and updates the board and scores
    bool undo_move(const bgf::Move<char>& move) override; //Reverts the last move and restores previous scores for AI search
    bool is_win(const bgf::Player<char>& player) const override; //Checks whether the player won after 9 moves are completed
    bool is_lose(const bgf::Player<char>& player) const override; //Checks whether the player lost (all 9 cells filled and fewer points than the opponent)
    bool is_draw(const bgf::Player<char>& player) const override; //Checks whether the game is a draw when scores are tied after 9 moves
    std::unique_ptr<bgf::Board<char>> clone() const override; //Creates a deep copy of the board for AI simulation
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; //Returns all available empty moves
}; 

class SUSSmartAIPlayer : public bgf::Player<char> {
private: 
    char opponent_symbol() const; //Returns the opponent's symbol ('U' for 'S', and 'S' for 'U')
    int evaluate_board(const bgf::Board<char>& sim_board) const; //Evaluates board score difference from the AI player's perspective
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const; //Recursive Minimax search over cloned board states

public: 
    SUSSmartAIPlayer(std::string name, char symbol); //Constructor initializing AI player with name, symbol, and AI type

    std::optional<bgf::Move<char>> choose_move() override; //Chooses the best move for the AI player
};

class SUSConsoleUI : public bgf::ConsoleUI<char> { 
public: 
    SUSConsoleUI(); 

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override; //Sets up the two players (S and U), including AI support
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override; //Reads a move from a human player
};