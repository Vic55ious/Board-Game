//2.Four-In-A-Row (.cpp file)
#include "FourInARow_Game.h"
#include <algorithm> 
#include <iostream> 
#include <limits> 

//FourInARowBoard

FourInARowBoard::FourInARowBoard() 
    : bgf::Board<char>(6, 7, BLANK) { 
} 

int FourInARowBoard::count_open_windows(char sym) const { //Counts 4-cell lines that contain no opponent symbols
    char opp = (sym == 'X') ? 'O' : 'X'; //Determines opponent symbol
    int score = 0; //Accumulates heuristic window score

    auto score_window = [&](char a, char b, char c, char d) { //Lambda evaluating a 4-cell window
        int sym_cnt = (a == sym) + (b == sym) + (c == sym) + (d == sym); //Counts AI/player symbols in window
        int opp_cnt = (a == opp) + (b == opp) + (c == opp) + (d == opp); //Counts opponent symbols in window
        if (sym_cnt > 0 && opp_cnt > 0) return; //Window is blocked if both symbols are present
        if (sym_cnt == 3) score += 10; //Strong threat: three in a row with an empty cell
        else if (sym_cnt == 2) score += 3; //Moderate potential: two in a row
        if (opp_cnt == 3) score -= 12; //Urgent defense: opponent has three in a row with an empty cell
        else if (opp_cnt == 2) score -= 2; //Minor penalty for opponent pair
    }; 

    for (int r = 0; r < rows; ++r) { //Horizontal windows
        for (int c = 0; c <= columns - 4; ++c) { //Valid horizontal start columns
            score_window(board[r][c], board[r][c + 1], board[r][c + 2], board[r][c + 3]); //Evaluates horizontal window
        }
    } 

    for (int r = 0; r <= rows - 4; ++r) { //Vertical windows
        for (int c = 0; c < columns; ++c) { //All columns
            score_window(board[r][c], board[r + 1][c], board[r + 2][c], board[r + 3][c]); //Evaluates vertical window
        } // End of column loop
    } // End of row loop

    for (int r = 0; r <= rows - 4; ++r) { //Down-right diagonal windows (\)
        for (int c = 0; c <= columns - 4; ++c) { //Valid start columns
            score_window(board[r][c], board[r + 1][c + 1], board[r + 2][c + 2], board[r + 3][c + 3]); //Evaluates down-right window
        } 
    } 

    for (int r = 3; r < rows; ++r) { //Up-right diagonal windows (/)
        for (int c = 0; c <= columns - 4; ++c) { //Valid start columns
            score_window(board[r][c], board[r - 1][c + 1], board[r - 2][c + 2], board[r - 3][c + 3]); //Evaluates up-right window
        } 
    } 

    return score; 
} 

bool FourInARowBoard::update_board(const bgf::Move<char>& move) { 
    int col = move.get_y(); //Extracts the chosen column index from the move
    char sym = move.get_symbol(); //Extracts the player's symbol ('X' or 'O')

    if (col < 0 || col >= columns) { //Checks that the column index is within the valid range (0 to 6)
        return false; //Rejects the move if the column is out of bounds
    } 

    for (int r = rows - 1; r >= 0; --r) { //Searches from the bottom row (5) up to the top row (0) in the chosen column
        if (board[r][col] == BLANK) { //If the first empty cell in this column is found
            board[r][col] = sym; //Places the player's symbol in this cell
            move_history.emplace_back(r, col); //Records exact placed cell (r, col) in history
            ++n_moves; //Increments the executed moves counter by 1
            return true; //Returns true to indicate the move succeeded
        } 
    }

    return false; // Returns false if the column is completely full and has no empty cell
} 

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) {
    if (move_history.empty() || n_moves <= 0) { //Ensures there is a move to undo
        return false; //Returns false if history is empty
    } 

    int last_r = move_history.back().first; //Gets row of the most recently placed piece
    int last_c = move_history.back().second; //Gets column of the most recently placed piece

    if (move.get_y() != -1 && move.get_y() != last_c) { //If a specific column was passed, ensure it matches the last move's column
        return false; //Rejects mismatched undo request
    } 

    board[last_r][last_c] = BLANK; //Clears the last placed piece back to BLANK
    move_history.pop_back(); //Removes the entry from history
    --n_moves; //Decrements the executed moves counter by 1
    return true; //Returns true to indicate the move was undone cleanly
} 

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const { 
    char s = player.get_symbol(); //Gets the symbol of the player being checked for a win

    //Checks 4 matching symbols in a row horizontally (from left to right)
    for (int r = 0; r < rows; ++r) { //Loops over all rows (0 to 5)
        for (int c = 0; c <= columns - 4; ++c) { //Loops over valid starting columns for a horizontal line of 4
            if (board[r][c] == s && board[r][c + 1] == s && //Checks the first two cells horizontally
                board[r][c + 2] == s && board[r][c + 3] == s) { //Checks the third and fourth cells horizontally
                return true; 
            } 
        } 
    } 

    //Checks 4 matching symbols in a row vertically (from top to bottom)
    for (int r = 0; r <= rows - 4; ++r) { //Loops over valid starting rows for a vertical line of 4
        for (int c = 0; c < columns; ++c) { //Loops over all columns (0 to 6)
            if (board[r][c] == s && board[r + 1][c] == s && //Checks the first two cells vertically
                board[r + 2][c] == s && board[r + 3][c] == s) { //Checks the third and fourth cells vertically
                return true; 
            } 
        } 
    } 

    //Checks 4 matching symbols in a row diagonally down-right (\)
    for (int r = 0; r <= rows - 4; ++r) { //Loops over valid starting rows
        for (int c = 0; c <= columns - 4; ++c) { //Loops over valid starting columns
            if (board[r][c] == s && board[r + 1][c + 1] == s && //Checks the first two cells on the down-right diagonal
                board[r + 2][c + 2] == s && board[r + 3][c + 3] == s) { //Checks the third and fourth cells on the same diagonal
                return true; 
            }
        }
    }

    //Checks 4 matching symbols in a row diagonally up-right (/)
    for (int r = 3; r < rows; ++r) { //Loops over starting rows from row 3 downwards
        for (int c = 0; c <= columns - 4; ++c) { //Loops over starting columns from 0 up to 3
            if (board[r][c] == s && board[r - 1][c + 1] == s && //Checks the first two cells on the up-right diagonal
                board[r - 2][c + 2] == s && board[r - 3][c + 3] == s) { //Checks the third and fourth cells on the same diagonal
                return true; 
            } 
        } 
    } 

    return false; 
} 

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const { 
    return n_moves == rows * columns && !is_win(player); //Draw if all 42 cells are filled and the player has not won
} 

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const { 
    return std::make_unique<FourInARowBoard>(*this); //Returns a unique_ptr to a deep copy of this FourInARowBoard
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const { 
    std::vector<bgf::Move<char>> moves; //Vector to store valid moves
    for (int c = 0; c < columns; ++c) { //Loops over all columns from 0 to 6
        if (board[0][c] == BLANK) { //Since pieces fill from bottom to top, the column is available while the top cell (row 0) is empty
            moves.emplace_back(0, c, symbol); //Adds a valid move in column c with the requested symbol
        } 
    } 
    return moves; 
} 

//FourInARowSmartAIPlayer

FourInARowSmartAIPlayer::FourInARowSmartAIPlayer(std::string name, char symbol) 
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) { 
} 

char FourInARowSmartAIPlayer::opponent_symbol() const { //Definition of helper returning the opponent's symbol
    return (this->symbol == 'X') ? 'O' : 'X'; //Returns 'O' if AI is 'X', otherwise returns 'X'
} 

int FourInARowSmartAIPlayer::evaluate_board(const bgf::Board<char>& sim_board, int depth) const { //Evaluates terminal or depth-limited board state
    bgf::Player<char> ai_probe(this->name, this->symbol, bgf::PlayerType::AI); //Probe player for the AI symbol
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN); //Probe player for the opponent symbol

    if (sim_board.is_win(ai_probe)) return 100000 - depth * 100; //Prefers faster wins
    if (sim_board.is_win(opp_probe)) return -100000 + depth * 100; //Delays inevitable losses if any
    if (sim_board.is_draw(ai_probe)) return 0; //Neutral score for draw

    const FourInARowBoard* fir_board = dynamic_cast<const FourInARowBoard*>(&sim_board); //Downcasts to FourInARowBoard for heuristic score
    int score = 0; //Accumulates positional and window score

    if (fir_board) { //Adds center column preference and 4-cell window heuristic
        int center_col = fir_board->get_columns() / 2; //Center column (index 3)
        int center_count = 0; //Counts AI pieces in center column
        for (int r = 0; r < fir_board->get_rows(); ++r) { //Loops over rows in center column
            if (fir_board->get_cell(r, center_col) == this->symbol) { //Checks if cell belongs to AI
                ++center_count; //Increments center count
            }
        } 
        score += center_count * 4; //Center control bonus
        score += fir_board->count_open_windows(this->symbol); //Adds open-window evaluation
    } 

    return score; //Returns evaluated board score
} 

int FourInARowSmartAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const { //Minimax with alpha-beta pruning
    bgf::Player<char> ai_probe(this->name, this->symbol, bgf::PlayerType::AI); //Probe player for AI
    if (sim_board.game_is_over(ai_probe) || depth >= MAX_DEPTH) { //Base case: game over or depth limit reached
        return evaluate_board(sim_board, depth); //Returns evaluated score
    } 

    char turn_symbol = is_maximizing ? this->symbol : opponent_symbol(); //Picks symbol for current simulated turn
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(turn_symbol); //Gets all available columns
    if (moves.empty()) { //Base case: no valid moves left
        return evaluate_board(sim_board, depth); //Evaluates board state
    } 

    if (is_maximizing) { //Maximizing player's turn (AI)
        int best = std::numeric_limits<int>::min(); //Initializes best score
        for (const auto& move : moves) { //Tries each candidate column
            sim_board.update_board(move); //Applies move on cloned board
            best = std::max(best, minimax(sim_board, depth + 1, alpha, beta, false)); //Recurses for minimizing opponent
            sim_board.undo_move(move); //Reverts move on cloned board
            alpha = std::max(alpha, best); //Updates alpha bound
            if (beta <= alpha) break; //Prunes remaining branches (beta cutoff)
        } 
        return best; //Returns best score for maximizing turn
    } else { //Minimizing player's turn (Opponent)
        int best = std::numeric_limits<int>::max(); //Initializes best score
        for (const auto& move : moves) { //Tries each candidate column
            sim_board.update_board(move); //Applies move on cloned board
            best = std::min(best, minimax(sim_board, depth + 1, alpha, beta, true)); //Recurses for maximizing AI
            sim_board.undo_move(move); //Reverts move on cloned board
            beta = std::min(beta, best); //Updates beta bound
            if (beta <= alpha) break; //Prunes remaining branches (alpha cutoff)
        } 
        return best; //Returns best score for minimizing turn
    } 
} 

std::optional<bgf::Move<char>> FourInARowSmartAIPlayer::choose_move() { //Selects the best column move using Minimax + Alpha-Beta
    const bgf::Board<char>* board = this->get_board_ptr(); //Gets read-only pointer to actual game board
    if (!board) return std::nullopt; //Returns nullopt if board pointer is null

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone(); //Clones board so the live game board is never mutated
    if (!sim_board) return std::nullopt; //Returns nullopt if cloning fails

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol); //Gets valid column moves
    if (candidates.empty()) return std::nullopt; //Returns nullopt if board is full

    int best_score = std::numeric_limits<int>::min(); //Tracks best move score
    std::optional<bgf::Move<char>> best_move = std::nullopt; //Tracks best move found

    for (const auto& move : candidates) { //Evaluates every available column
        sim_board->update_board(move); //Applies candidate move on cloned board
        int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false); //Runs Minimax with alpha-beta
        sim_board->undo_move(move); //Reverts candidate move on cloned board

        if (score > best_score) { //Updates best move when a better score is found
            best_score = score; //Stores new best score
            best_move = move; //Stores new best move
        }
    } 

    return best_move; 
} 

//FourInARowConsoleUI

FourInARowConsoleUI::FourInARowConsoleUI() 
    : bgf::ConsoleUI<char>(3) { 
} 

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() { 
    auto make_player = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> { 
        std::string name = prompt_player_name(label); //Prompts the user for the player's name
        bgf::PlayerType type = prompt_player_type(label); //Prompts the user for the player's type (Human, Random, or AI)

        if (type == bgf::PlayerType::RANDOM) { //If a random player was selected
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym); //Returns a pointer to a RandomPlayer instance
        } else if (type == bgf::PlayerType::AI) { //If a Smart AI player was selected
            return std::make_shared<FourInARowSmartAIPlayer>(name, sym); //Returns a pointer to a FourInARowSmartAIPlayer instance
        } 
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN); //Returns a pointer to a human Player instance
    }; 

    return { //Returns the array of the two players
        make_player("Player X", 'X'), //First player with symbol 'X'
        make_player("Player O", 'O') //Second player with symbol 'O'
    }; 
} 

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) { 
    int col;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() //Prints the player's name and symbol
              << "), enter column (0 to 6): "; //Prompts to enter column index from 0 to 6

    while (!(std::cin >> col) || col < 0 || col > 6) { //Validates that the input is an integer between 0 and 6
        std::cin.clear(); //Clears the error flag on std::cin when invalid input is entered
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //Discards the rest of the invalid line
        std::cout << "Invalid input. Enter a number between 0 and 6: "; //Asks to enter the input again
    } // End of validation loop

    return bgf::Move<char>(0, col, player.get_symbol()); //Returns the move object with the chosen column and player symbol
} 
