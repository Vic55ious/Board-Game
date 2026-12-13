#include "Numerical_Game.h"
#include <iostream>
#include <limits>

//NumericalBoard

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) { // Calls Board<int> constructor to create a 3x3 grid filled with zeros
    for (int i = 0; i < 10; ++i) { // Loop over all numbers from 0 to 9
        used[i] = false; // Marks every number as not used yet
    }
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x(); // Extracts the row index from the move
    int y = move.get_y(); // Extracts the column index from the move
    int num = move.get_symbol(); // Extracts the chosen number from the move

    if (!in_bounds(x, y) || board[x][y] != BLANK) { // Checks that coordinates are within bounds and the cell is empty
        return false;
    }

    if (num < 1 || num > 9 || used[num]) { // Checks that the number is between 1 and 9 and was not used before
        return false;
    }

    board[x][y] = num; // Stores the number in the board
    used[num] = true; // Marks the number as used
    ++n_moves;
    return true;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    for (int i = 0; i < 3; ++i) { // Loop to check all three rows and all three columns
        if (board[i][0] != BLANK && board[i][1] != BLANK && board[i][2] != BLANK && // Row i must be completely filled
            board[i][0] + board[i][1] + board[i][2] == 15) { // and its sum must be 15
            return true;
        }
        if (board[0][i] != BLANK && board[1][i] != BLANK && board[2][i] != BLANK && // Column i must be completely filled
            board[0][i] + board[1][i] + board[2][i] == 15) { // and its sum must be 15
            return true;
        }
    }

    if (board[0][0] != BLANK && board[1][1] != BLANK && board[2][2] != BLANK && // Main diagonal must be completely filled
        board[0][0] + board[1][1] + board[2][2] == 15) { // and its sum must be 15
        return true;
    }

    return board[0][2] != BLANK && board[1][1] != BLANK && board[2][0] != BLANK && // Anti-diagonal must be completely filled
           board[0][2] + board[1][1] + board[2][0] == 15; // and its sum must be 15
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player); // Draw if all 9 cells are filled and nobody reached 15
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves; // Vector to store available moves
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) { // Checks if the cell is empty
                for (int num = 1; num <= 9; ++num) { // Tries every number from 1 to 9
                    if (!used[num] && num % 2 == symbol % 2) { // Number must be unused and match the player's parity (1 = odd, 2 = even)
                        moves.emplace_back(i, j, num); // Adds a valid move at (i, j) with this number
                    }
                }
            }
        }
    }
    return moves;
}

//NumericalConsoleUI

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() { // Setting up both players
    auto make_player = [this](const std::string& label, int sym) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label); // Prompts the user to enter the player's name
        bgf::PlayerType type = prompt_player_type(label); // Prompts the user to choose the player's type

        while (type == bgf::PlayerType::AI) { // Smart AI is not supported in this game, so ask again
            std::cout << "Smart AI is not available in this game. Please choose Human or Random.\n";
            type = prompt_player_type(label);
        }

        if (type == bgf::PlayerType::RANDOM) {
            return std::make_shared<bgf::RandomPlayer<int>>(name, sym);
        }
        return std::make_shared<bgf::Player<int>>(name, sym, bgf::PlayerType::HUMAN);
    };

    return { // Returns the array of the two players
        make_player("Player 1 (Odd)", 1),
        make_player("Player 2 (Even)", 2)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) { // Reading a human move
    int x, y, num;
    int sym = player.get_symbol(); // 1 = odd player, 2 = even player

    std::cout << "\n" << player.get_name()
              << (sym == 1 ? " (Odd: 1,3,5,7,9)" : " (Even: 2,4,6,8)")
              << ", enter row, col (0-2) and number: ";

    while (true) {
        if (!(std::cin >> x >> y >> num)) { // Input is not three integers
            std::cout << "Invalid input. Enter numbers only: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (x < 0 || x > 2 || y < 0 || y > 2) { // Row or column is outside the board
            std::cout << "Out of bounds. Enter row and col (0-2) and your number: ";
            continue;
        }

        if (num < 1 || num > 9) { // Number is outside 1-9
            std::cout << "Number must be between 1 and 9. Try again: ";
            continue;
        }

        if (num % 2 != sym % 2) { // Number has the wrong parity for this player
            std::cout << "You must enter " << (sym == 1 ? "an ODD (1, 3, 5, 7, 9)" : "an EVEN (2, 4, 6, 8)")
                      << " number. Try again: ";
            continue;
        }

        break; // Everything is valid
    }

    return bgf::Move<int>(x, y, num); // Returns a move object with row, column, and number
}
