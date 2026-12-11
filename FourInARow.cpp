//2.Four-In-A-Row (.cpp file)
#include "FourInARow_Game.h" 
#include <iostream> 
#include <limits> 

//Four-In-A-Row Board

FourInARowBoard::FourInARowBoard()
    : bgf::Board<char>(6, 7, BLANK) { 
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
            ++n_moves; //Increments the executed moves counter by 1
            return true; 
        } 
    } 

    return false; //Returns false if the column is completely full and has no empty cell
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

    return false; //Returns false if no four-in-a-row alignment is found
} 

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const { 
    return n_moves == rows * columns && !is_win(player); //Draw if all 42 cells are filled and the player has not won
} 

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const { 
    std::vector<bgf::Move<char>> moves; //Stores valid move
    for (int c = 0; c < columns; ++c) { //Loops over all columns from 0 to 6
        if (board[0][c] == BLANK) { //Since pieces fill from bottom to top, the column is available while the top cell (row 0) is empty
            moves.emplace_back(0, c, symbol); //Adds a valid move in column c with the requested symbol
        } 
    } 
    return moves; 
}

//Four-In-A-Row ConsoleUI

FourInARowConsoleUI::FourInARowConsoleUI() 
    : bgf::ConsoleUI<char>(3) { 
} 

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowConsoleUI::setup_players() { 
    auto make_player = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> { 
        std::string name = prompt_player_name(label); //Prompts the user for the player's name
        bgf::PlayerType type = prompt_player_type(label); //Prompts the user for the player's type

        if (type == bgf::PlayerType::RANDOM) { //If a random player was selected
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym); //Returns a pointer to a random Player instance
        } 
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN); //Returns a pointer to a human Player instance
    }; 

    return { //Returns the array of the two players
        make_player("Player X", 'X'), //First player with symbol 'X'
        make_player("Player O", 'O') //Second player with symbol 'O'
    }; 
}

std::optional<bgf::Move<char>> FourInARowConsoleUI::get_human_move(const bgf::Player<char>& player) { //Reading a column from a human player
    int col; //Store the chosen column index
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() //Prints the player's name and symbol
              << "), enter column (0 to 6): "; //Prompts to enter column index from 0 to 6

    while (!(std::cin >> col) || col < 0 || col > 6) { //Validates that the input is an integer between 0 and 6
        std::cin.clear(); //Clears the error flag on std::cin when invalid input is entered
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); //Discards the rest of the invalid line
        std::cout << "Invalid input. Enter a number between 0 and 6: "; //Asks to enter the input again
    } 

    return bgf::Move<char>(0, col, player.get_symbol()); //Returns the move object with the chosen column and player symbol
} 
