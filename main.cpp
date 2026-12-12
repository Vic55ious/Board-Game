#include "BoardGame_Framework.h"
#include "Memory.h"
#include "Numerical.h"
#include "Misere.h"
#include "Diamond.h"
#include <iostream>
#include <string>
#include <memory>
#include <limits>

using namespace std;

// Clear the input buffer
void clear()
{
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Ask a yes/no question
bool ask(const string &question)
{
    string answer;
    while (true)
    {
        cout << question << " (y/n): ";
        cin >> answer;
        clear();
        if (answer == "y" || answer == "Y")
            return true;
        if (answer == "n" || answer == "N")
            return false;
        cout << "Invalid input. Please enter 'y' or 'n'.\n";
    }
}

template <typename BoardT, typename UIT, typename SymbolT = char>
void play()
{
    auto ui = make_shared<UIT>();
    auto board = make_shared<BoardT>();
    auto players = ui->setup_players();
    bgf::GameEngine<SymbolT> game(board, players, ui);
    game.run();
    if (cin.fail())
    {
        clear();
    }
}

int main()
{
    while (true)
    {
        cout << "\n==============================\n"
             << "   FCAI Board Games Menu\n"
             << "==============================\n"
             << "1. Memory Tic Tac Toe\n"
             << "2. Numerical Tic Tac Toe\n"
             << "3. Misere Tic Tac Toe\n"
             << "4. Diamond Tic Tac Toe\n"
             << "0. Exit\n"
             << "==============================\n"
             << "Choose a game: ";

        int choice;
        if (!(cin >> choice))
        {
            cout << "Invalid input. Please enter a number.\n";
            clear();
            continue;
        }
        clear();

        switch (choice)
        {
        case 1:
            do
            {
                play<MemoryBoard, MemoryConsoleUI>();
            } while (ask("Do you want to play Memory Tic Tac Toe again?"));
            break;

        case 2:
            do
            {
                play<NumericalBoard, NumericalConsoleUI, int>();
            } while (ask("Do you want to play Numerical Tic Tac Toe again?"));
            break;

        case 3:
            do
            {
                play<MisereBoard, MisereConsoleUI>();
            } while (ask("Do you want to play Misere Tic Tac Toe again?"));
            break;

        case 4:
            do
            {
                play<DiamondBoard, DiamondConsoleUI>();
            } while (ask("Do you want to play Diamond Tic Tac Toe again?"));
            break;

        case 0:
            if (ask("Are you sure you want to exit?"))
            {
                cout << "Exiting the game. Goodbye!\n";
                return 0;
            }
            break;

        default:
            cout << "Invalid choice. Try again.\n";
            break;
        }
    }
    return 0;
}