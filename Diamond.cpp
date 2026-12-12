#include "Diamond.h"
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

//DiamondConsoleUI

DiamondConsoleUI::DiamondConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> DiamondConsoleUI::setup_players() { // Setting up both players
    auto make_player = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label); // Prompts the user to enter the player's name
        bgf::PlayerType type = prompt_player_type(label); // Prompts the user to choose the player's type

        // TODO (Smart AI): when the AI player class is ready, replace this loop with:
        // if (type == bgf::PlayerType::AI) return std::make_shared<YourAIPlayer>(name, sym);
        while (type == bgf::PlayerType::AI) { // Smart AI is not added yet, so ask again
            std::cout << "Smart AI is not available in this game. Please choose Human or Random.\n";
            type = prompt_player_type(label);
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
