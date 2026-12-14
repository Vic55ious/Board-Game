#include "Word Tic-tac-toe.h"
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>

using namespace std;

// ==================== WordBoard ====================

WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, ' ')
{
    ifstream file("dic.txt");
    string word;

    while (file >> word)
    {
        for (int i = 0; i < (int)word.size(); i++)
        {
            word[i] = toupper(word[i]);
        }
        dict.insert(word);
    }
}

bool WordBoard::is_valid_word(char a, char b, char c) const
{
    if (a == blank || b == blank || c == blank)
    {
        return false;
    }

    string word = "";
    word += a;
    word += b;
    word += c;

    return dict.count(word) > 0;
}

bool WordBoard::update_board(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();
    char ch = toupper(move.get_symbol());

    if (!in_bounds(x, y) || board[x][y] != blank || ch < 'A' || ch > 'Z')
    {
        return false;
    }

    board[x][y] = ch;
    n_moves++;
    return true;
}

bool WordBoard::undo_move(const bgf::Move<char> &move)
{
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == blank)
    {
        return false;
    }

    board[x][y] = blank;
    n_moves--;
    return true;
}

unique_ptr<bgf::Board<char>> WordBoard::clone() const
{
    return make_unique<WordBoard>(*this);
}

bool WordBoard::is_win(const bgf::Player<char> &player) const
{
    // Check rows
    for (int i = 0; i < 3; i++)
    {
        if (is_valid_word(board[i][0], board[i][1], board[i][2]))
        {
            return true;
        }
    }

    // Check columns
    for (int j = 0; j < 3; j++)
    {
        if (is_valid_word(board[0][j], board[1][j], board[2][j]))
        {
            return true;
        }
    }

    // Check diagonals
    if (is_valid_word(board[0][0], board[1][1], board[2][2]))
    {
        return true;
    }
    if (is_valid_word(board[0][2], board[1][1], board[2][0]))
    {
        return true;
    }

    return false;
}

bool WordBoard::is_draw(const bgf::Player<char> &player) const
{
    return n_moves == 9 && !is_win(player);
}

vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const
{
    vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == blank)
            {
                for (char ch = 'A'; ch <= 'Z'; ch++)
                {
                    moves.push_back(bgf::Move<char>(i, j, ch));
                }
            }
        }
    }

    return moves;
}

// ==================== WordAIPlayer ====================

WordAIPlayer::WordAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

bool WordAIPlayer::opponent_can_win(WordBoard &sim) const
{
    for (const auto &opp_move : sim.get_valid_moves(this->symbol))
    {
        sim.update_board(opp_move);
        bool win = sim.is_win(*this);
        sim.undo_move(opp_move);

        if (win)
        {
            return true;
        }
    }
    return false;
}

optional<bgf::Move<char>> WordAIPlayer::choose_move()
{
    const bgf::Board<char> *base = this->get_board_ptr();
    if (!base)
    {
        return nullopt;
    }

    auto cloned = base->clone();
    WordBoard *sim = dynamic_cast<WordBoard *>(cloned.get());
    if (!sim)
    {
        return nullopt;
    }

    vector<bgf::Move<char>> moves = sim->get_valid_moves(this->symbol);
    if (moves.empty())
    {
        return nullopt;
    }

    // 1. Check if any move wins immediately
    for (const auto &move : moves)
    {
        sim->update_board(move);
        bool win = sim->is_win(*this);
        sim->undo_move(move);

        if (win)
        {
            return move;
        }
    }

    // 2. Collect safe moves (moves that don't give the opponent an immediate win)
    vector<bgf::Move<char>> safe_moves;
    for (const auto &move : moves)
    {
        sim->update_board(move);
        bool opp_wins = opponent_can_win(*sim);
        sim->undo_move(move);

        if (!opp_wins)
        {
            safe_moves.push_back(move);
        }
    }

    // 3. Pick a random safe move if available, otherwise fallback to any valid move
    if (!safe_moves.empty())
    {
        uniform_int_distribution<int> dist(0, static_cast<int>(safe_moves.size()) - 1);
        return safe_moves[dist(rng)];
    }

    return moves[0];
}

// ==================== WordConsoleUI ====================

WordConsoleUI::WordConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

array<shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players()
{
    array<shared_ptr<bgf::Player<char>>, 2> players;

    // Player 1
    string name1 = prompt_player_name("Player 1");
    bgf::PlayerType type1 = prompt_player_type("Player 1");
    if (type1 == bgf::PlayerType::HUMAN)
    {
        players[0] = make_shared<bgf::Player<char>>(name1, '1', bgf::PlayerType::HUMAN);
    }
    else if (type1 == bgf::PlayerType::AI)
    {
        players[0] = make_shared<WordAIPlayer>(name1, '1');
    }
    else
    {
        players[0] = make_shared<bgf::RandomPlayer<char>>(name1, '1');
    }

    // Player 2
    string name2 = prompt_player_name("Player 2");
    bgf::PlayerType type2 = prompt_player_type("Player 2");
    if (type2 == bgf::PlayerType::HUMAN)
    {
        players[1] = make_shared<bgf::Player<char>>(name2, '2', bgf::PlayerType::HUMAN);
    }
    else if (type2 == bgf::PlayerType::AI)
    {
        players[1] = make_shared<WordAIPlayer>(name2, '2');
    }
    else
    {
        players[1] = make_shared<bgf::RandomPlayer<char>>(name2, '2');
    }

    return players;
}

optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char> &player)
{
    int x, y;
    char ch;

    cout << "\n"
         << player.get_name() << ", enter row, col (0-2) and letter (A-Z): ";

    while (true)
    {
        if (!(cin >> x >> y >> ch))
        {
            cout << "Invalid input. Enter row, col (0-2) and letter (A-Z): ";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        if (x < 0 || x > 2 || y < 0 || y > 2 || !isalpha(ch))
        {
            cout << "Invalid move. Enter row, col (0-2) and letter (A-Z): ";
            continue;
        }

        break;
    }

    ch = toupper(ch);
    return bgf::Move<char>(x, y, ch);
}