//1.SUS (.cpp file)
#include "SUS.h"
#include <algorithm> 
#include <iostream> 
#include <limits> 

//SUSBoard

SUSBoard::SUSBoard() 
    : bgf::Board<char>(3, 3, BLANK) {  
} 

int SUSBoard::count_sus() const { //Counts S-U-S sequences on the board
    int total = 0; //The count of S-U-S sequences

    for (int i = 0; i < 3; ++i) { //Loops over rows and columns from 0 to 2
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') { //Checks if row i is S-U-S
            ++total; //Increments the counter by one if the condition holds in the row
        } 
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') { //Checks if column i is S-U-S
            ++total; //Increments the counter by one if the condition holds in the column
        } 
    } 

    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') { //Checks the main diagonal
        ++total; //Increments the counter by one if the condition holds on the main diagonal
    } 
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') { //Checks the anti-diagonal
        ++total; //Increments the counter by one if the condition holds on the anti-diagonal
    } 

    return total; 
} 

bool SUSBoard::update_board(const bgf::Move<char>& move) { 
    int x = move.get_x(); //Extracts the row index from the move
    int y = move.get_y(); //Extracts the column index from the move
    char sym = move.get_symbol(); //Extracts the player's symbol ('S' or 'U')

    if (!in_bounds(x, y) || board[x][y] != BLANK) { //Checks that coordinates are within bounds and the cell is empty
        return false; //Rejects the move if it is invalid or the cell is occupied
    } 

    s_history.push_back(s_points); //Saves 'S' score before applying the move
    u_history.push_back(u_points); //Saves 'U' score before applying the move

    int before = count_sus(); //Counts the number of S-U-S sequences before executing the move

    board[x][y] = sym; //Places the symbol in cell (x, y)
    ++n_moves; //Increments the executed moves counter by 1

    int after = count_sus(); //Counts the number of S-U-S sequences after executing the move
    int gained = after - before; //Computes the number of new sequences formed by this move

    if (gained > 0) { //If one or more new sequences were formed
        if (sym == 'S') { //If the player plays with 'S'
            s_points += gained; //Adds the earned points to player 'S'
        } else if (sym == 'U') { //If the player plays with 'U'
            u_points += gained; //Adds the earned points to player 'U'
        }
    } 

    return true; 
} 

bool SUSBoard::undo_move(const bgf::Move<char>& move) { 
    int x = move.get_x(); //Extracts the row index from the move
    int y = move.get_y(); //Extracts the column index from the move

    if (!in_bounds(x, y) || board[x][y] == BLANK || s_history.empty() || u_history.empty()) { //Ensures cell is occupied and history exists
        return false; 
    } 

    board[x][y] = BLANK; //Clears the cell back to BLANK
    --n_moves; //Decrements the executed moves counter by 1
    s_points = s_history.back(); //Restores 'S' score before the move
    u_points = u_history.back(); //Restores 'U' score before the move
    s_history.pop_back(); //Removes the restored 'S' score entry
    u_history.pop_back(); //Removes the restored 'U' score entry

    return true; 
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const { 
    if (n_moves < 9) { //A win is not decided before all nine cells are filled
        return false; 
    } 

    if (player.get_symbol() == 'S') { //If the player plays with symbol 'S'
        return s_points > u_points; //Wins if 'S' points are greater than 'U' points
    } 
    return u_points > s_points; //Otherwise player 'U' wins if their points are greater than 'S' points
} 

bool SUSBoard::is_draw(const bgf::Player<char>& player) const { 
    return n_moves == 9 && s_points == u_points && !is_win(player); //Draw when 9 moves are completed, points are equal, and the player has not won
} 

bool SUSBoard::is_lose(const bgf::Player<char>& player) const { //The engine calls this after each move, so a finished game is always detected
    if (n_moves < 9) { //A loss is not decided before all nine cells are filled
        return false; 
    } 

    if (player.get_symbol() == 'S') { //If the player plays with symbol 'S'
        return s_points < u_points; //Loses if 'S' points are less than 'U' points (the engine then announces the opponent as the winner)
    } 
    return u_points < s_points; //Otherwise player 'U' loses if their points are less than 'S' points
} 

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const { //Definition of clone to copy the board for AI search
    return std::make_unique<SUSBoard>(*this); //Returns a unique_ptr to a copy of this SUSBoard
} 

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const { 
    std::vector<bgf::Move<char>> moves; //Vector to store valid moves
    for (int i = 0; i < 3; ++i) { //Loops over rows from 0 to 2
        for (int j = 0; j < 3; ++j) { //Loops over columns from 0 to 2
            if (board[i][j] == BLANK) { //If the cell is empty
                moves.emplace_back(i, j, symbol); //Adds a new move at (i, j) with the requested symbol
            } 
        } 
    }
    return moves; 
}

//SUSSmartAIPlayer

SUSSmartAIPlayer::SUSSmartAIPlayer(std::string name, char symbol) 
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
} 

char SUSSmartAIPlayer::opponent_symbol() const { 
    return (this->symbol == 'S') ? 'U' : 'S'; //Returns 'U' if AI is 'S', otherwise returns 'S'
}

int SUSSmartAIPlayer::evaluate_board(const bgf::Board<char>& sim_board) const { 
    const SUSBoard* sus_b = dynamic_cast<const SUSBoard*>(&sim_board); //Downcasts simulation board to SUSBoard to read scores
    bgf::Player<char> ai_probe(this->name, this->symbol, bgf::PlayerType::AI); //Probe player for the AI symbol
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN); //Probe player for the opponent symbol

    if (sim_board.is_win(ai_probe)) return 100; //High positive score if the AI wins
    if (sim_board.is_win(opp_probe)) return -100; //High negative score if the opponent wins
    if (sus_b) { //If score information is accessible from SUSBoard
        return (this->symbol == 'S') ? (sus_b->s_points - sus_b->u_points) * 10 //Score difference when AI is 'S'
                                     : (sus_b->u_points - sus_b->s_points) * 10; //Score difference when AI is 'U'
    } 
    return 0;
} 

int SUSSmartAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const { 
    bgf::Player<char> ai_probe(this->name, this->symbol, bgf::PlayerType::AI); 
    if (sim_board.game_is_over(ai_probe)) { //Base case: stop when the simulated game is over
        return evaluate_board(sim_board); //Returns evaluated score of the finished state
    } 

    char turn_symbol = is_maximizing ? this->symbol : opponent_symbol(); //Picks symbol for current simulated turn
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(turn_symbol); //Gets all empty cells for this turn
    if (moves.empty()) { //Base case: no remaining moves
        return evaluate_board(sim_board); //Evaluates board when no moves remain
    } 

    if (is_maximizing) { //Maximizing player's turn (AI)
        int best = std::numeric_limits<int>::min(); //Initializes best score to lowest possible integer
        for (const auto& move : moves) { //Tries each candidate move
            sim_board.update_board(move); //Applies move on simulated board
            best = std::max(best, minimax(sim_board, depth + 1, false)); //Recurses for minimizing opponent turn
            sim_board.undo_move(move); //Undoes move to restore board state
        }
        return best; //Returns best score found for maximizing turn
    } else { //Minimizing player's turn (Opponent)
        int best = std::numeric_limits<int>::max(); //Initializes best score to highest possible integer
        for (const auto& move : moves) { //Tries each candidate move
            sim_board.update_board(move); //Applies move on simulated board
            best = std::min(best, minimax(sim_board, depth + 1, true)); //Recurses for maximizing AI turn
            sim_board.undo_move(move); //Undoes move to restore board state
        }
        return best; //Returns best score found for minimizing turn
    } 
} 

std::optional<bgf::Move<char>> SUSSmartAIPlayer::choose_move() { //Selects the best move using Minimax on a cloned board
    const bgf::Board<char>* board = this->get_board_ptr(); //Gets read-only pointer to actual game board
    if (!board) return std::nullopt; //Returns nullopt if board pointer is null

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone(); //Clones the board so the real board is never mutated during search
    if (!sim_board) return std::nullopt; //Returns nullopt if cloning fails

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol); //Gets valid moves for AI symbol
    if (candidates.empty()) return std::nullopt; //Returns nullopt if no valid moves exist

    int best_score = std::numeric_limits<int>::min(); //Tracks highest move evaluation score
    std::optional<bgf::Move<char>> best_move = std::nullopt; //Tracks best move found

    for (const auto& move : candidates) { //Evaluates every valid move
        sim_board->update_board(move); //Applies candidate move on cloned board
        int score = minimax(*sim_board, 0, false); //Runs Minimax assuming opponent plays next
        sim_board->undo_move(move); //Undoes candidate move on cloned board

        if (score > best_score) { //Updates best move when a strictly better score is found
            best_score = score; //Stores new best score
            best_move = move; //Stores new best move
        }
    } 

    return best_move;
} 

//SUSConsoleUI

SUSConsoleUI::SUSConsoleUI() 
    : bgf::ConsoleUI<char>(3) { 
} 

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() { 
    auto make_one = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> { 
        std::string name = prompt_player_name(label); //Prompts the user for the player's name
        bgf::PlayerType type = prompt_player_type(label); //Prompts the user for the player's type (Human, Random, or AI)

        if (type == bgf::PlayerType::RANDOM) { //If a random player was selected
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym); //Returns a pointer to a RandomPlayer instance
        } else if (type == bgf::PlayerType::AI) { //If a Smart AI player was selected
            return std::make_shared<SUSSmartAIPlayer>(name, sym); //Returns a pointer to a SUSSmartAIPlayer instance
        } 
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN); //Returns a pointer to a human Player instance
    };

    return { //Returns the array of the two players
        make_one("Player S", 'S'), //First player with symbol 'S'
        make_one("Player U", 'U') //Second player with symbol 'U'
    }; 
}

std::optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) { 
    int x, y; 
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() //Prints the player's name and symbol
              << "), enter row and col (0 to 2): "; //Prompts to enter row and column from 0 to 2

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) { //Validates that the input is valid and within bounds
        std::cin.clear(); //Clears the error flag on std::cin when invalid input is entered
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //Discards the rest of the invalid line
        std::cout << "Invalid input. Enter two numbers between 0 and 2: "; //Asks to enter the input again
    } 

    return bgf::Move<char>(x, y, player.get_symbol()); //Returns the move object with row, column, and symbol
}