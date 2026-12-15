#include "Diamond.h"
#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <limits>

//DiamondBoard

DiamondBoard::DiamondBoard()
    : bgf::Board<char>(7, 7, OUTSIDE) { // Calls Board<char> constructor to create a 7x7 grid where every cell starts outside the diamond
    for (int i = 0; i < 7; ++i) { // Loop over every cell of the 7x7 grid
        for (int j = 0; j < 7; ++j) {
            if (is_inside_diamond(i, j)) { // Only the cells that form the diamond can be played
                board[i][j] = BLANK; // Makes the cell empty and playable
            }
        }
    }
}

bool DiamondBoard::is_inside_diamond(int x, int y) {
    if (x < 0 || x > 6 || y < 0 || y > 6) { // Outside the 7x7 grid
        return false;
    }
    return std::abs(x - 3) + std::abs(y - 3) <= 3; // A cell is in the diamond if its distance from the center (3, 3) is at most 3
}

bool DiamondBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(); // Extracts the row index from the move
    int y = move.get_y(); // Extracts the column index from the move
    char sym = move.get_symbol(); // Extracts the player's symbol ('X' or 'O')

    if (!is_inside_diamond(x, y) || board[x][y] != BLANK) { // Checks that the cell is inside the diamond and empty
        return false;
    }

    board[x][y] = sym; // Stores the symbol in the board
    ++n_moves;
    return true;
}

bool DiamondBoard::has_segment(char s, int length, int dir) const {
    for (int i = 0; i < rows; ++i) { // Tries every cell as the start of a segment
        for (int j = 0; j < columns; ++j) {
            int count = 0; // How many consecutive cells of symbol s we found from (i, j)
            while (count < length &&
                   in_bounds(i + count * DIR_ROW[dir], j + count * DIR_COL[dir]) && // Stays inside the 7x7 grid
                   board[i + count * DIR_ROW[dir]][j + count * DIR_COL[dir]] == s) { // The next cell belongs to the player
                ++count;
            }
            if (count == length) { // Found 'length' consecutive cells in this direction
                return true;
            }
        }
    }
    return false;
}

bool DiamondBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int dir3 = 0; dir3 < 4; ++dir3) { // Direction of the line of three
        if (!has_segment(s, 3, dir3)) { // The player has no line of three in this direction
            continue;
        }
        for (int dir4 = 0; dir4 < 4; ++dir4) { // Direction of the line of four
            if (dir4 != dir3 && has_segment(s, 4, dir4)) { // The two lines must be in different directions
                return true; // Two lines in different directions can share at most one mark, so this is a win
            }
        }
    }
    return false;
}

bool DiamondBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == PLAYABLE_CELLS && !is_win(player); // Draw if all 25 cells are filled and the player has not won
}

std::vector<bgf::Move<char>> DiamondBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves; // Vector to store available moves
    for (int i = 0; i < 7; ++i) {
        for (int j = 0; j < 7; ++j) {
            if (board[i][j] == BLANK) { // Checks if the cell is empty (cells outside the diamond are never BLANK)
                moves.emplace_back(i, j, symbol); // Adds a valid move at (i, j) with the given symbol
            }
        }
    }
    return moves;
}

bool DiamondBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(); // Extracts the row index from the move
    int y = move.get_y(); // Extracts the column index from the move

    if (!is_inside_diamond(x, y) || board[x][y] == BLANK) { // Nothing to undo if the cell is outside the diamond or already empty
        return false;
    }

    board[x][y] = BLANK; // Empties the cell again
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> DiamondBoard::clone() const {
    return std::make_unique<DiamondBoard>(*this); // Copies the whole board (the copy constructor copies the grid and n_moves)
}

//DiamondMinimaxPlayer

DiamondMinimaxPlayer::DiamondMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI), // Same as a normal player but its type is AI
      opponent("Opponent", (symbol == 'X') ? 'O' : 'X', bgf::PlayerType::HUMAN) { // The other player uses the other symbol (built once, not at every recursive call)
}

int DiamondMinimaxPlayer::count_runs(const std::vector<std::vector<char>>& matrix, char s) const {
    const int dir_row[4] = { 0, 1, 1, 1 }; // Row step of each direction: horizontal, vertical, diagonal, anti-diagonal
    const int dir_col[4] = { 1, 0, 1, -1 }; // Column step of each direction
    int n = static_cast<int>(matrix.size()); // The grid is n x n (7 x 7)
    int score = 0;

    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            if (matrix[i][j] != s) continue; // A run can only start on a cell that holds the symbol

            for (int d = 0; d < 4; ++d) {
                int prev_i = i - dir_row[d]; // The cell just before (i, j) in this direction
                int prev_j = j - dir_col[d];
                bool continues_a_run = prev_i >= 0 && prev_i < n && prev_j >= 0 && prev_j < n && matrix[prev_i][prev_j] == s;
                if (continues_a_run) continue; // Count each run once, from its first cell only

                int length = 0; // Length of the run that starts at (i, j)
                int ci = i, cj = j;
                while (ci >= 0 && ci < n && cj >= 0 && cj < n && matrix[ci][cj] == s) {
                    ++length;
                    ci += dir_row[d];
                    cj += dir_col[d];
                }
                if (length >= 2) { // Single marks are not a line yet
                    score += length * length; // Squared, so a line of 4 is worth much more than two lines of 2
                }
            }
        }
    }
    return score;
}

int DiamondMinimaxPlayer::evaluate(const bgf::Board<char>& sim_board) const {
    const std::vector<std::vector<char>>& matrix = sim_board.get_board_matrix(); // The real symbols on the copy of the board
    return count_runs(matrix, this->symbol) - count_runs(matrix, opponent.get_symbol()); // Good for me if my lines are longer than his
}

int DiamondMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing) const {
    if (sim_board.is_win(*this)) return WIN_SCORE - depth; // I won (winning sooner is better)
    if (sim_board.is_win(opponent)) return depth - WIN_SCORE; // The opponent won (losing later is less bad)
    if (sim_board.is_draw(*this)) return 0; // Board is full and nobody won
    if (depth == MAX_DEPTH) return evaluate(sim_board); // Stop looking ahead and just estimate how good the position is

    if (is_maximizing) { // My turn: I pick the move with the highest score
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move); // Try the move
            best_score = std::max(best_score, minimax(sim_board, depth + 1, alpha, beta, false)); // See what the opponent can do after it
            sim_board.undo_move(move); // Take the move back (backtracking)

            alpha = std::max(alpha, best_score); // Best score I am already sure to get
            if (alpha >= beta) break; // The opponent would never allow this branch, so stop exploring it (pruning)
        }
        return best_score;
    }
    else { // Opponent's turn: he picks the move with the lowest score for me
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent.get_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, alpha, beta, true));
            sim_board.undo_move(move);

            beta = std::min(beta, best_score); // Best score the opponent is already sure to force
            if (alpha >= beta) break; // I would never allow this branch, so stop exploring it (pruning)
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> DiamondMinimaxPlayer::choose_move() {
    const bgf::Board<char>* board = this->get_board_ptr(); // The real board (read only)
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = board->clone(); // Private copy to experiment on
    if (!sim_board) return std::nullopt;

    std::vector<bgf::Move<char>> candidates = sim_board->get_valid_moves(this->symbol); // All moves I can play now
    if (candidates.empty()) return std::nullopt;

    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& move : candidates) {
        sim_board->update_board(move); // Try my move
        int score = minimax(*sim_board, 1, best_score, std::numeric_limits<int>::max(), false); // Now it is the opponent's turn (best_score as alpha skips moves that cannot beat the best one)
        sim_board->undo_move(move); // Take it back

        if (score > best_score) { // Keep the best move found so far
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

//DiamondConsoleUI

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() { // Setting up both players
    auto make_player = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label); // Prompts the user to enter the player's name
        bgf::PlayerType type = prompt_player_type(label); // Prompts the user to choose the player's type (Human, Random or Smart AI)

        if (type == bgf::PlayerType::AI) { // Smart AI chosen
            return std::make_shared<DiamondMinimaxPlayer>(name, sym);
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };

    return { // Returns the array of the two players
        make_player("Player X", 'X'),
        make_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> DiamondConsoleUI::get_human_move(const bgf::Player<char>& player) { // Reading a human move
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 6): ";

    while (true) {
        if (!(std::cin >> x >> y)) { // Input is not two integers
            std::cout << "Invalid input. Enter two numbers between 0 and 6: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (x < 0 || x > 6 || y < 0 || y > 6) { // Row or column is outside the 7x7 grid
            std::cout << "Out of bounds. Enter row and col (0 to 6): ";
            continue;
        }

        if (!DiamondBoard::is_inside_diamond(x, y)) { // Cell exists in the grid but is not part of the diamond
            std::cout << "That cell is outside the diamond. Try again: ";
            continue;
        }

        break; // Everything is valid
    }

    return bgf::Move<char>(x, y, player.get_symbol()); // Returns a move object with row, column, and symbol
}
