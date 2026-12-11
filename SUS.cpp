//1.SUS (.cpp file)
#include "SUS_Game.h" 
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
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') { /Checks the anti-diagonal
        ++total; //Increments the counter by one if the condition holds on the anti-diagonal
    } 

    return total; //Returns the total number of S-U-S sequences
}

bool SUSBoard::update_board(const bgf::Move<char>& move) { 
    int x = move.get_x(); //Extracts the row index from the move
    int y = move.get_y(); //Extracts the column index from the move
    char sym = move.get_symbol(); //Extracts the player's symbol ('S' or 'U')

    if (!in_bounds(x, y) || board[x][y] != BLANK) { //Checks that coordinates are within bounds and the cell is empty
        return false; 
    } 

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

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) { //A win is not decided before all nine cells are filled
        return false; //Returns false as long as fewer than 9 moves are completed
    } 

    if (player.get_symbol() == 'S') { //If the player plays with symbol 'S'
        return s_points > u_points; //Wins if 'S' points are greater than 'U' points
    } 
    return u_points > s_points; //Otherwise player 'U' wins if their points are greater than 'S' points
} 

bool SUSBoard::is_draw(const bgf::Player<char>& player) const { 
    return n_moves == 9 && s_points == u_points && !is_win(player); //Draw when 9 moves are completed, points are equal, and the player has not won
} 

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const { 
    std::vector<bgf::Move<char>> moves; 
    for (int i = 0; i < 3; ++i) { //Loops over rows from 0 to 2
        for (int j = 0; j < 3; ++j) { //Loops over columns from 0 to 2
            if (board[i][j] == BLANK) { //If the cell is empty
                moves.emplace_back(i, j, symbol); //Adds a new move at (i, j) with the requested symbol
            }
        } 
    } 
    return moves; 
} 

//SUSConsoleUI

SUSConsoleUI::SUSConsoleUI() 
    : bgf::ConsoleUI<char>(3) {
} 

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() { 
    auto make_one = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> { 
        std::string name = prompt_player_name(label); //Prompts the user for the player's name
        bgf::PlayerType type = prompt_player_type(label); //Prompts the user for the player's type

        if (type == bgf::PlayerType::RANDOM) { //If a random player was selected
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym); //Returns a pointer to a RandomPlayer instance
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
