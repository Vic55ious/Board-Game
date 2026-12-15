#include "5x5 Tic-Tac-Toe.h"
#include <iostream>
#include <limits>
#include <algorithm>

using namespace std;

// ==================== FiveByFiveBoard ====================

FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, ' ')
{
}

int FiveByFiveBoard::count_three(char sym) const
{
    int count = 0;

    // Check rows
    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == sym && board[i][j + 1] == sym && board[i][j + 2] == sym)
            {
                count++;
            }
        }
    }

    // Check columns
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == sym && board[i + 1][j] == sym && board[i + 2][j] == sym)
            {
                count++;
            }
        }
    }

    // Check main diagonals (top-left to bottom-right)
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == sym && board[i + 1][j + 1] == sym && board[i + 2][j + 2] == sym)
            {
                count++;
            }
        }
    }

    // Check anti-diagonals (top-right to bottom-left)
    for (int i = 0; i < 3; i++)
    {
        for (int j = 2; j < 5; j++)
        {
            if (board[i][j] == sym && board[i + 1][j - 1] == sym && board[i + 2][j - 2] == sym)
            {
                count++;
            }
        }
    }

    return count;
}

bool FiveByFiveBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] != BLANK || n_moves >= 24)
    {
        return false;
    }

    board[x][y] = move.get_symbol();
    n_moves++;
    return true;
}

bool FiveByFiveBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
    {
        return false;
    }

    board[x][y] = BLANK;
    n_moves--;
    return true;
}

unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const
{
    return make_unique<FiveByFiveBoard>(*this);
}

bool FiveByFiveBoard::is_win(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
    {
        return false;
    }

    char sym = player.get_symbol();
    char other = (sym == 'X') ? 'O' : 'X';

    return count_three(sym) > count_three(other);
}

bool FiveByFiveBoard::is_lose(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
    {
        return false;
    }

    char sym = player.get_symbol();
    char other = (sym == 'X') ? 'O' : 'X';

    return count_three(sym) < count_three(other);
}

bool FiveByFiveBoard::is_draw(const bgf::Player<char> &player) const
{
    if (n_moves < 24)
    {
        return false;
    }

    char sym = player.get_symbol();
    char other = (sym == 'X') ? 'O' : 'X';

    return count_three(sym) == count_three(other);
}

vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    if (n_moves >= 24)
    {
        return moves;
    }

    for (int i = 0; i < 5; i++)
    {
        for (int j = 0; j < 5; j++)
        {
            if (board[i][j] == BLANK)
            {
                moves.push_back(bgf::Move<char>(i, j, symbol));
            }
        }
    }

    return moves;
}

// ==================== FiveByFiveAIPlayer ====================

FiveByFiveAIPlayer::FiveByFiveAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

char FiveByFiveAIPlayer::opponent_symbol() const
{
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFiveAIPlayer::minimax(FiveByFiveBoard &board, int depth, int alpha, int beta, bool is_maximizing)
{
    // Base case: If the game is over or depth limit reached, evaluate the board
    if (depth == 0 || board.get_n_moves() >= 24)
    {
        return board.count_three(this->symbol) - board.count_three(opponent_symbol());
    }

    if (is_maximizing)
    {
        int best = -1000000;
        for (const auto &move : board.get_valid_moves(this->symbol))
        {
            board.update_board(move);
            best = max(best, minimax(board, depth - 1, alpha, beta, false));
            board.undo_move(move);

            alpha = max(alpha, best);
            if (beta <= alpha)
            {
                break; // Alpha-Beta Cutoff
            }
        }
        return best;
    }
    else
    {
        int best = 1000000;
        for (const auto &move : board.get_valid_moves(opponent_symbol()))
        {
            board.update_board(move);
            best = min(best, minimax(board, depth - 1, alpha, beta, true));
            board.undo_move(move);

            beta = min(beta, best);
            if (beta <= alpha)
            {
                break; // Alpha-Beta Cutoff
            }
        }
        return best;
    }
}

optional<bgf::Move<char>> FiveByFiveAIPlayer::choose_move()
{
    const bgf::Board<char> *base = this->get_board_ptr();
    if (!base)
    {
        return nullopt;
    }

    auto cloned = base->clone();
    FiveByFiveBoard *sim = dynamic_cast<FiveByFiveBoard *>(cloned.get());
    if (!sim)
    {
        return nullopt;
    }

    vector<bgf::Move<char>> moves = sim->get_valid_moves(this->symbol);
    if (moves.empty())
    {
        return nullopt;
    }

    bgf::Move<char> best_move = moves[0];
    int best_score = -1000000;
    int alpha = -1000000;
    int beta = 1000000;

    for (const auto &move : moves)
    {
        sim->update_board(move);
        int score = minimax(*sim, 2, alpha, beta, false);
        sim->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
        alpha = max(alpha, best_score);
    }

    return best_move;
}

// ==================== FiveByFiveConsoleUI ====================

FiveByFiveConsoleUI::FiveByFiveConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    // Player 1 (X)
    string name1 = prompt_player_name("Player X");
    bgf::PlayerType type1 = prompt_player_type("Player X");
    if (type1 == bgf::PlayerType::HUMAN)
    {
        players[0] = make_shared<bgf::Player<char>>(name1, 'X', bgf::PlayerType::HUMAN);
    }
    else if (type1 == bgf::PlayerType::AI)
    {
        players[0] = make_shared<FiveByFiveAIPlayer>(name1, 'X');
    }
    else
    {
        players[0] = make_shared<bgf::RandomPlayer<char>>(name1, 'X');
    }

    // Player 2 (O)
    string name2 = prompt_player_name("Player O");
    bgf::PlayerType type2 = prompt_player_type("Player O");
    if (type2 == bgf::PlayerType::HUMAN)
    {
        players[1] = make_shared<bgf::Player<char>>(name2, 'O', bgf::PlayerType::HUMAN);
    }
    else if (type2 == bgf::PlayerType::AI)
    {
        players[1] = make_shared<FiveByFiveAIPlayer>(name2, 'O');
    }
    else
    {
        players[1] = make_shared<bgf::RandomPlayer<char>>(name2, 'O');
    }

    return players;
}

optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;

    cout << "\n"
         << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-4): ";

    while (true)
    {
        if (!(cin >> x >> y))
        {
            cout << "Invalid input. Enter two numbers (0-4): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (x < 0 || x > 4 || y < 0 || y > 4)
        {
            cout << "Out of bounds. Enter row and col (0-4): ";
            continue;
        }

        break;
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}