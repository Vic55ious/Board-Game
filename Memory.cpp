#include "Memory_Game.h" 
#include <iostream> 
#include <limits> 

//MemoryBoard

MemoryBoard::MemoryBoard() 
    : bgf::Board<char>(3, 3, BLANK) { // Calls Board<char> constructor to create a 3x3 grid filled with spaces
} 

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(); // Extracts the row index from the move
    int y = move.get_y(); // Extracts the column index from the move
    char sym = move.get_symbol(); // Extracts the player's symbol ('X' or 'O')

    if (!in_bounds(x, y) || board[x][y] != BLANK) { // Checks that coordinates are within bounds and the cell is empty
        return false; 
    } 

    board[x][y] = sym; // Stores the real symbol ('X' or 'O') in the internal board
    ++n_moves; 
    return true; 
} 

bool MemoryBoard::is_win(const bgf::Player<char>& player) const { 
    char s = player.get_symbol(); 

    for (int i = 0; i < 3; ++i) { // Loop to check all three rows and all three columns
        if ((board[i][0] == s && board[i][1] == s && board[i][2] == s) || 
            (board[0][i] == s && board[1][i] == s && board[2][i] == s)) { 
            return true; // Returns true if 3 matching symbols form a row or column
        }
    } 

    return (board[0][0] == s && board[1][1] == s && board[2][2] == s) || // Checks the main diagonal
           (board[0][2] == s && board[1][1] == s && board[2][0] == s); // Checks the anti-diagonal
} 

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player); // Draw if all 9 cells are filled and the player has not won
} 

std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves; // Vector to store available moves
    for (int i = 0; i < 3; ++i) { 
        for (int j = 0; j < 3; ++j) { 
            if (board[i][j] == BLANK) { // Checks if the cell is empty on the real board
                moves.emplace_back(i, j, symbol); // Adds a valid move at (i, j) with the given symbol
            }
        } 
    } 
    return moves; 
}

std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const { 
    std::vector<std::vector<char>> hidden_board = board; // Copies the real board into a temporary matrix for display only
    for (int i = 0; i < 3; ++i) { 
        for (int j = 0; j < 3; ++j) { 
            if (hidden_board[i][j] != BLANK) { // If the cell contains a placed mark ('X' or 'O')
                hidden_board[i][j] = HIDDEN; // Replaces the real mark with the hidden symbol '?'
            } 
        } 
    } 
    return hidden_board; // Returns the hidden board so ConsoleUI can print it to the screen
} 

//MemoryConsoleUI

MemoryConsoleUI::MemoryConsoleUI() 
    : bgf::ConsoleUI<char>(3) { 
} 

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() { // Setting up both players
    auto make_player = [this](const std::string& label, char sym) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label); // Prompts the user to enter the player's name

        // Show only the 2 options this game supports (no Smart AI)
        std::cout << "Choose " << label << " type:\n"
                  << "1. Human\n"
                  << "2. Random Computer\n> ";

        int choice = 1;
        while (!(std::cin >> choice) || choice < 1 || choice > 2) { // Repeat until the input is 1 or 2
            std::cin.clear();                                                   // Reset cin after a bad input (e.g. letters)
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Throw away the rest of the bad line
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, sym);
        }
        return std::make_shared<bgf::Player<char>>(name, sym, bgf::PlayerType::HUMAN);
    };

    return { // Returns the array of the two players
        make_player("Player X", 'X'),
        make_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) { // Reading a human move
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
