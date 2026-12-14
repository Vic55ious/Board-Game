//2.Four-In-A-Row (.h file)
#pragma once 

#include "BoardGame_Framework.h" 
#include <array> 
#include <memory> 
#include <optional> 
#include <utility> 
#include <vector> 

class FourInARowBoard : public bgf::Board<char> { 
private: 
    static constexpr char BLANK = ' '; //An empty cell
    std::vector<std::pair<int, int>> move_history; //Stores (row, col) of each placed piece so undo_move can revert cleanly

    int count_open_windows(char sym) const; //Counts potential 4-cell windows that are not blocked by the opponent

public:
    FourInARowBoard(); //Constructor to initialize an empty 6 rows x 7 columns board

    bool update_board(const bgf::Move<char>& move) override; //Places the symbol in the lowest empty row inside the chosen column
    bool undo_move(const bgf::Move<char>& move) override; //Reverts the last placed piece in the chosen column for AI search
    bool is_win(const bgf::Player<char>& player) const override; //Checks for 4 matching symbols in a row horizontally, vertically, or diagonally
    bool is_draw(const bgf::Player<char>& player) const override; //Checks for a draw when all 42 cells are filled with no winner
    std::unique_ptr<bgf::Board<char>> clone() const override; //Creates a deep copy of the board for AI simulation
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override; //Returns currently available columns for a move

    friend class FourInARowSmartAIPlayer; //Allows Smart AI to inspect board state and open windows for heuristic evaluation
}; 

class FourInARowSmartAIPlayer : public bgf::Player<char> { //Smart AI player class for Four-in-a-row inheriting from Player<char>
private: 
    static constexpr int MAX_DEPTH = 5; //Search depth limit to keep response fast on a 6x7 board

    char opponent_symbol() const; //Returns the opponent's symbol ('O' for 'X', and 'X' for 'O')
    int evaluate_board(const bgf::Board<char>& sim_board, int depth) const; //Evaluates board state from the AI player's perspective
    int minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const; //Minimax search with alpha-beta pruning

public: 
    FourInARowSmartAIPlayer(std::string name, char symbol); //Constructor initializing AI player with name, symbol, and AI type

    std::optional<bgf::Move<char>> choose_move() override; //Chooses the best column move for the AI player
}; 

class FourInARowConsoleUI : public bgf::ConsoleUI<char> { 
public: 
    FourInARowConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override; //Sets up the two players (X and O), including AI support
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override; //Reads column index (0 to 6) from a human player
};
