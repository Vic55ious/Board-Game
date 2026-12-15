//2.Four-In-A-Row (.cpp file)
#include "FourInARow.h"
#include <algorithm> 
#include <iostream> 
#include <limits> 

//FourInARowBoard

FourInARowBoard::FourInARowBoard() 
    : bgf::Board<char>(6, 7, BLANK) { 
} 

int FourInARowBoard::count_open_windows(char sym) const { //Scores 4-cell windows that contain no blocking symbols
    char opp = (sym == 'X') ? 'O' : 'X'; //Determines the opponent symbol
    int score = 0; //The accumulated heuristic score

    auto score_window = [&](char a, char b, char c, char d) { //Lambda that evaluates one 4-cell window
        int sym_cnt = (a == sym) + (b == sym) + (c == sym) + (d == sym); //Counts the symbols of 'sym' in the window
        int opp_cnt = (a == opp) + (b == opp) + (c == opp) + (d == opp); //Counts the opponent symbols in the window
        if (sym_cnt > 0 && opp_cnt > 0) { //A window containing both symbols is blocked
            return; 
        } 
        if (sym_cnt == 3) { //Strong threat: three symbols and one empty cell
            score += 10; 
        } else if (sym_cnt == 2) { //Moderate potential: two symbols and two empty cells
            score += 3; 
        } 
        if (opp_cnt == 3) { //Urgent defense: the opponent has three symbols and one empty cell
            score -= 12; 
        } else if (opp_cnt == 2) { //Minor penalty for an opponent pair
            score -= 2; 
        } 
    }; 

    for (int r = 0; r < rows; ++r) { //Horizontal windows
        for (int c = 0; c <= columns - 4; ++c) { //Loops over valid starting columns
            score_window(board[r][c], board[r][c + 1], board[r][c + 2], board[r][c + 3]); //Evaluates the horizontal window
        } 
    } 

    for (int r = 0; r <= rows - 4; ++r) { //Vertical windows
        for (int c = 0; c < columns; ++c) { //Loops over all columns
            score_window(board[r][c], board[r + 1][c], board[r + 2][c], board[r + 3][c]); //Evaluates the vertical window
        } 
    } 

    for (int r = 0; r <= rows - 4; ++r) { //Down-right diagonal windows (\)
        for (int c = 0; c <= columns - 4; ++c) { //Loops over valid starting columns
            score_window(board[r][c], board[r + 1][c + 1], board[r + 2][c + 2], board[r + 3][c + 3]); //Evaluates the down-right window
        } 
    } 

    for (int r = 3; r < rows; ++r) { //Up-right diagonal windows (/)
        for (int c = 0; c <= columns - 4; ++c) { //Loops over valid starting columns
            score_window(board[r][c], board[r - 1][c + 1], board[r - 2][c + 2], board[r - 3][c + 3]); //Evaluates the up-right window
        } 
    } 

    return score; 
} 

bool FourInARowBoard::update_board(const bgf::Move<char>& move) { 
    int col = move.get_y(); //Extracts the chosen column index from the move
    char sym = move.get_symbol(); //Extracts the player's symbol ('X' or 'O')

    if (col < 0 || col >= columns) { //Checks that the column index is within bounds
        return false; //Rejects the move if the column is invalid
    } 

    for (int r = rows - 1; r >= 0; --r) { //Searches from the bottom row up to the top row in the chosen column
        if (board[r][col] == BLANK) { //If the lowest empty cell in this column is found
            board[r][col] = sym; //Places the symbol in cell (r, col)
            move_history.emplace_back(r, col); //Saves the placed cell so undo_move can revert it
            ++n_moves; //Increments the executed moves counter by 1
            return true; 
        } 
    } 

    return false; //Rejects the move if the column is full
} 

bool FourInARowBoard::undo_move(const bgf::Move<char>& move) { 
    if (move_history.empty() || n_moves <= 0) { //Ensures there is a move to undo
        return false; 
    } 

    int last_r = move_history.back().first; //Gets the row of the most recently placed piece
    int last_c = move_history.back().second; //Gets the column of the most recently placed piece

    if (move.get_y() != -1 && move.get_y() != last_c) { //If a column was passed, it must match the last move's column
        return false; 
    } 

    board[last_r][last_c] = BLANK; //Clears the cell back to BLANK
    move_history.pop_back(); //Removes the restored cell from history
    --n_moves; //Decrements the executed moves counter by 1

    return true; 
} 

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const { 
    char s = player.get_symbol(); //Gets the symbol of the player being checked

    for (int r = 0; r < rows; ++r) { //Checks 4 matching symbols horizontally
        for (int c = 0; c <= columns - 4; ++c) { //Loops over valid starting columns
            if (board[r][c] == s && board[r][c + 1] == s && //Checks the first two cells of the line
                board[r][c + 2] == s && board[r][c + 3] == s) { //Checks the last two cells of the line
                return true; 
            } 
        } 
    } 

    for (int r = 0; r <= rows - 4; ++r) { //Checks 4 matching symbols vertically
        for (int c = 0; c < columns; ++c) { //Loops over all columns
            if (board[r][c] == s && board[r + 1][c] == s && //Checks the first two cells of the line
                board[r + 2][c] == s && board[r + 3][c] == s) { //Checks the last two cells of the line
                return true; 
            } 
        } 
    } 

    for (int r = 0; r <= rows - 4; ++r) { //Checks 4 matching symbols on the down-right diagonal (\)
        for (int c = 0; c <= columns - 4; ++c) { //Loops over valid starting columns
            if (board[r][c] == s && board[r + 1][c + 1] == s && //Checks the first two cells of the diagonal
                board[r + 2][c + 2] == s && board[r + 3][c + 3] == s) { //Checks the last two cells of the diagonal
                return true; 
            } 
        } 
    } 

    for (int r = 3; r < rows; ++r) { //Checks 4 matching symbols on the up-right diagonal (/)
        for (int c = 0; c <= columns - 4; ++c) { //Loops over valid starting columns
            if (board[r][c] == s && board[r - 1][c + 1] == s && //Checks the first two cells of the diagonal
                board[r - 2][c + 2] == s && board[r - 3][c + 3] == s) { //Checks the last two cells of the diagonal
                return true; 
            } 
        } 
    } 

    return false; 
} 

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const { 
    return n_moves == rows * columns && !is_win(player); //Draw when all 42 cells are filled and the player has not won
} 

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const { //Definition of clone to copy the board for AI search
    return std::make_unique<FourInARowBoard>(*this); //Returns a unique_ptr to a copy of this FourInARowBoard
} 

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const { 
    std::vector<bgf::Move<char>> moves; //Vector to store valid moves
    for (int c = 0; c < columns; ++c) { //Loops over all columns
        if (board[0][c] == BLANK) { //The column is available while its top cell is empty
            moves.emplace_back(0, c, symbol); //Adds a new move in column c with the requested symbol
        } 
    } 
    return moves; 
} 

//FourInARowSmartAIPlayer

FourInARowSmartAIPlayer::FourInARowSmartAIPlayer(std::string name, char symbol) 
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) { 
} 

char FourInARowSmartAIPlayer::opponent_symbol() const { 
    return (this->symbol == 'X') ? 'O' : 'X'; //Returns 'O' if AI is 'X', otherwise returns 'X'
} 

int FourInARowSmartAIPlayer::evaluate_board(const bgf::Board<char>& sim_board, int depth) const { 
    const FourInARowBoard* fir_b = dynamic_cast<const FourInARowBoard*>(&sim_board); //Downcasts simulation board to FourInARowBoard to use the heuristic
    bgf::Player<char> ai_probe(this->name, this->symbol, bgf::PlayerType::AI); //Probe player for the AI symbol
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN); //Probe player for the opponent symbol

    if (sim_board.is_win(ai_probe)) return 100000 - depth * 100; //High positive score if the AI wins (faster wins score higher)
    if (sim_board.is_win(opp_probe)) return -100000 + depth * 100; //High negative score if the opponent wins (later losses score higher)
    if (sim_board.is_draw(ai_probe)) return 0; //Neutral score for a draw

    int score = 0; //The accumulated positional score
    if (fir_b) { //If the heuristic is accessible from FourInARowBoard
        int center_col = fir_b->get_columns() / 2; //Center column index
        for (int r = 0; r < fir_b->get_rows(); ++r) { //Loops over rows of the center column
            if (fir_b->get_cell(r, center_col) == this->symbol) { //If the cell belongs to the AI
                score += 4; //Adds a center control bonus
            } 
        } 
        score += fir_b->count_open_windows(this->symbol); //Adds the open-window evaluation
    } 
    return score; 
} 

int FourInARowSmartAIPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const { 
    bgf::Player<char> ai_probe(this->name, this->symbol, bgf::PlayerType::AI); 
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN); 
    if (sim_board.game_is_over(ai_probe) || sim_board.is_win(opp_probe) || depth >= MAX_DEPTH) { //Base case: game is over or the depth limit is reached
        return evaluate_board(sim_board, depth); //Returns evaluated score of the state
    } 

    char turn_symbol = is_maximizing ? this->symbol : opponent_symbol(); //Picks symbol for current simulated turn
    std::vector<bgf::Move<char>> moves = sim_board.get_valid_moves(turn_symbol); //Gets all available columns for this turn
    if (moves.empty()) { //Base case: no remaining moves
        return evaluate_board(sim_board, depth); //Evaluates board when no moves remain
    } 

    if (is_maximizing) { //Maximizing player's turn (AI)
        int best = std::numeric_limits<int>::min(); //Initializes best score to lowest possible integer
        for (const auto& move : moves) { //Tries each candidate column
            sim_board.update_board(move); //Applies move on simulated board
            best = std::max(best, minimax(sim_board, depth + 1, alpha, beta, false)); //Recurses for minimizing opponent turn
            sim_board.undo_move(move); //Undoes move to restore board state
            alpha = std::max(alpha, best); //Updates the alpha bound
            if (beta <= alpha) { //Prunes the remaining branches
                break; 
            } 
        } 
        return best; //Returns best score found for maximizing turn
    } else { //Minimizing player's turn (Opponent)
        int best = std::numeric_limits<int>::max(); //Initializes best score to highest possible integer
        for (const auto& move : moves) { //Tries each candidate column
            sim_board.update_board(move); //Applies move on simulated board
            best = std::min(best, minimax(sim_board, depth + 1, alpha, beta, true)); //Recurses for maximizing AI turn
            sim_board.undo_move(move); //Undoes move to restore board state
            beta = std::min(beta, best); //Updates the beta bound
            if (beta <= alpha) { //Prunes the remaining branches
                break; 
            } 
        } 
        return best; //Returns best score found for minimizing turn
    } 
} 

std::optional<bgf::Move<char>> FourInARowSmartAIPlayer::choose_move() { //Selects the best column using Minimax with alpha-beta on a cloned board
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
        int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false); //Runs Minimax assuming opponent plays next
        sim_board->undo_move(move); //Undoes candidate move on cloned board

        if (score > best_score) { //Updates best move when a strictly better score is found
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
    auto make_one = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> { 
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
        make_one("Player X", 'X'), //First player with symbol 'X'
        make_one("Player O", 'O') //Second player with symbol 'O'
    }; 
} 

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) { 
    int col; 
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() //Prints the player's name and symbol
              << "), enter column (0 to 6): "; //Prompts to enter a column from 0 to 6

    while (!(std::cin >> col) || col < 0 || col > 6) { //Validates that the input is valid and within bounds
        std::cin.clear(); //Clears the error flag on std::cin when invalid input is entered
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //Discards the rest of the invalid line
        std::cout << "Invalid input. Enter a number between 0 and 6: "; //Asks to enter the input again
    } 

    return bgf::Move<char>(0, col, player.get_symbol()); //Returns the move object with the chosen column and player symbol
}