#include "Misere.h"
#include <algorithm>
#include <iostream>
#include <limits>

//MisereBoard

MisereBoard::MisereBoard()
    : bgf::Board<char>(3, 3, BLANK) { // Calls Board<char> constructor to create a 3x3 grid filled with spaces
}

bool MisereBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(); // Extracts the row index from the move
    int y = move.get_y(); // Extracts the column index from the move
    char sym = move.get_symbol(); // Extracts the player's symbol ('X' or 'O')

    if (!in_bounds(x, y) || board[x][y] != BLANK) { // Checks that coordinates are within bounds and the cell is empty
        return false;
    }

    board[x][y] = sym; // Stores the symbol in the board
    ++n_moves;
    return true;
}

bool MisereBoard::is_win(const bgf::Player<char>& player) const {
    return false; // Nobody wins by making a line in Misere, a player can only lose (see is_lose)
}

bool MisereBoard::is_lose(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

    for (int i = 0; i < 3; ++i) { // Loop to check all three rows and all three columns
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) ||
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) {
            return true; // The player completed a row or column of his own symbols, so he loses
        }
    }

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) || // Checks the main diagonal
           (board[0][2] == s && board[1][1] == s && board[2][0] == s); // Checks the anti-diagonal
}

bool MisereBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_lose(player); // Draw if all 9 cells are filled and the player did not complete a line
}

std::vector<bgf::Move<char>> MisereBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves; // Vector to store available moves
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) { // Checks if the cell is empty
                moves.emplace_back(i, j, symbol); // Adds a valid move at (i, j) with the given symbol
            }
        }
    }
    return moves;
}

bool MisereBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x(); // Extracts the row index from the move
    int y = move.get_y(); // Extracts the column index from the move

    if (!in_bounds(x, y) || board[x][y] == BLANK) { // Nothing to undo if the cell is outside the board or already empty
        return false;
    }

    board[x][y] = BLANK; // Empties the cell again
    --n_moves;
    return true;
}

std::unique_ptr<bgf::Board<char>> MisereBoard::clone() const {
    return std::make_unique<MisereBoard>(*this); // Copies the whole board (the copy constructor copies the grid and n_moves)
}

//MisereMinimaxPlayer

MisereMinimaxPlayer::MisereMinimaxPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) { // Same as a normal player but its type is AI
}

char MisereMinimaxPlayer::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X'; // The other player uses the other symbol
}

int MisereMinimaxPlayer::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI); // Stand-in for me, because is_lose() needs a Player
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN); // Stand-in for the opponent

    if (sim_board.is_lose(self_probe)) return depth - 10; // I completed a line, so I lost (losing later is less bad)
    if (sim_board.is_lose(opp_probe)) return 10 - depth; // The opponent completed a line, so I won (winning sooner is better)
    if (sim_board.is_draw(self_probe)) return 0; // Board is full and nobody lost

    if (is_maximizing) { // My turn: I pick the move with the highest score
        int best_score = std::numeric_limits<int>::min();
        for (const auto& move : sim_board.get_valid_moves(this->symbol)) {
            sim_board.update_board(move); // Try the move
            best_score = std::max(best_score, minimax(sim_board, depth + 1, false)); // See what the opponent can do after it
            sim_board.undo_move(move); // Take the move back (backtracking)
        }
        return best_score;
    }
    else { // Opponent's turn: he picks the move with the lowest score for me
        int best_score = std::numeric_limits<int>::max();
        for (const auto& move : sim_board.get_valid_moves(opponent_symbol())) {
            sim_board.update_board(move);
            best_score = std::min(best_score, minimax(sim_board, depth + 1, true));
            sim_board.undo_move(move);
        }
        return best_score;
    }
}

std::optional<bgf::Move<char>> MisereMinimaxPlayer::choose_move() {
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
        int score = minimax(*sim_board, 0, false); // Now it is the opponent's turn
        sim_board->undo_move(move); // Take it back

        if (score > best_score) { // Keep the best move found so far
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

//MisereConsoleUI

MisereConsoleUI::MisereConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MisereConsoleUI::setup_players() { // Setting up both players
    auto make_player = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label); // Prompts the user to enter the player's name
        bgf::PlayerType type = prompt_player_type(label); // Prompts the user to choose the player's type (Human, Random or Smart AI)

        if (type == bgf::PlayerType::AI) { // Smart AI chosen
            return std::make_shared<MisereMinimaxPlayer>(name, sym);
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

std::optional<bgf::Move<char>> MisereConsoleUI::get_human_move(const bgf::Player<char>& player) { // Reading a human move
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
              << "), enter row and col (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) { // Validates that inputs are integers within bounds
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol()); // Returns a move object with row, column, and symbol
}
