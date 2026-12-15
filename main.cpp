#include "BoardGame_Framework.h"
#include "XO_Game.h"
#include "Memory.h"
#include "Infinity.h"
#include "Numerical.h"
#include "FourByFour_Game.h"
#include "Pyramid_Game.h"
#include "Diamond.h"
#include "Misere.h"
#include "FourInARow.h"
#include "SUS.h"
#include "5x5 Tic-Tac-Toe.h"
#include "Word Tic-tac-toe.h"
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
             << "1.  SUS\n"
             << "2.  Four In A Row\n"
             << "3.  5x5 Tic Tac Toe\n"
             << "4.  Word Tic Tac Toe\n"
             << "5.  Misere Tic Tac Toe\n"
             << "6.  Diamond Tic Tac Toe\n"
             << "7.  4x4 Tic Tac Toe\n"
             << "8.  Pyramid Tic Tac Toe\n"
             << "9.  Numerical Tic Tac Toe\n"
             << "10. Infinity Tic-Tac-Toe \n"
             << "11. Memory Tic Tac Toe\n"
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
                play<SUSBoard, SUSConsoleUI>();
            } while (ask("Do you want to play SUS again?"));
            break;

        case 2:
            do
            {
                play<FourInARowBoard, FourInARowConsoleUI>();
            } while (ask("Do you want to play Four-In-A-Row again?"));
            break;

        case 3:
            do
            {
                play<FiveByFiveBoard, FiveByFiveConsoleUI>();
            } while (ask("Do you want to play 5x5 Tic Tac Toe again?"));
            break;

        case 4:
            do
            {
                play<WordBoard, WordConsoleUI>();
            } while (ask("Do you want to play Word Tic Tac Toe again?"));
            break;

        case 5:
            do
            {
                play<MisereBoard, MisereConsoleUI>();
            } while (ask("Do you want to play Misere Tic Tac Toe again?"));
            break;

        case 6:
            do
            {
                play<DiamondBoard, DiamondConsoleUI>();
            } while (ask("Do you want to play Diamond Tic Tac Toe again?"));
            break;

        case 7:
            do
            {
                play<FourByFourBoard, FourByFourConsoleUI>();
            } while (ask("Do you want to play 4x4 Tic Tac Toe again?"));
            break;

        case 8:
            do
            {
                play<PyramidBoard, PyramidConsoleUI>();
            } while (ask("Do you want to play Pyramid Tic Tac Toe again?"));
            break;

        case 9:
            do
            {
                play<NumericalBoard, NumericalConsoleUI, int>();
            } while (ask("Do you want to play Numerical Tic Tac Toe again?"));
            break;

        case 10:
            do
            {
                play<InfinityBoard, InfinityConsoleUI>();
            } while (ask("Do you want to play Infinity Tic Tac Toe again?"));
            break;

        case 11:
            do
            {
                play<MemoryBoard, MemoryConsoleUI>();
            } while (ask("Do you want to play Memory Tic Tac Toe again?"));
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