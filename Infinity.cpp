#include "Infinity.h"
#include <iostream>
#include <limits>

using namespace std;

// ==================== InfinityBoard ====================

InfinityBoard::InfinityBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = move.get_symbol();
    move_history.push({ x, y });
    n_moves++;

    // After 6 moves remove the oldest mark
    if (move_history.size() > 6) {
        pair<int, int> oldest = move_history.front();
        move_history.pop();
        board[oldest.first][oldest.second] = BLANK;
    }

    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

    // Check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym) {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++) {
        if (board[0][j] == sym && board[1][j] == sym && board[2][j] == sym) {
            return true;
        }
    }

    // Check diagonals
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym) {
        return true;
    }
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym) {
        return true;
    }

    return false;
}

bool InfinityBoard::is_draw(const bgf::Player<char>& player) const {
    return false; // Board never fills up
}

vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

// ==================== InfinityConsoleUI ====================

InfinityConsoleUI::InfinityConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

array<shared_ptr<bgf::Player<char>>, 2> InfinityConsoleUI::setup_players() {
    array<shared_ptr<bgf::Player<char>>, 2> players;

    // Player 1 (X)
    string name1 = prompt_player_name("Player X");
    bgf::PlayerType type1 = prompt_player_type("Player X");
    if (type1 == bgf::PlayerType::HUMAN) {
        players[0] = make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    } else {
        players[0] = make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }

    // Player 2 (O)
    string name2 = prompt_player_name("Player O");
    bgf::PlayerType type2 = prompt_player_type("Player O");
    if (type2 == bgf::PlayerType::HUMAN) {
        players[1] = make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    } else {
        players[1] = make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }

    return players;
}

optional<bgf::Move<char>> InfinityConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;

    cout << "\n" << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-2): ";

    while (true) {
        if (!(cin >> x >> y)) {
            cout << "Invalid input. Enter two numbers (0-2): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (x < 0 || x > 2 || y < 0 || y > 2) {
            cout << "Out of bounds. Enter row and col (0-2): ";
            continue;
        }

        break;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}