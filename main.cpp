
#include "BoardGame_Framework.h"
#include "SUS_Game.h"
#include "FourInRow_Game.h"
#include "FiveByFive_Game.h"
#include "Word_Game.h"
#include "Misere_Game.h"
#include "DiamondTicTacToe.h"
#include "FourByFour_Game.h"
#include "PyramidTicTacToe.h"
#include "Numerical_Game.h"
#include "Obstacles_Game.h"
#include "Memory_Game.h"
 
#include <iostream>
#include <limits>
#include <memory>
using namespace std;
 
template <typename T, typename BoardT, typename UIT>
void play_game() {
    auto ui = make_shared<UIT>();
    auto board = make_shared<BoardT>();
    auto players = ui->setup_players();
 
    bgf::GameEngine<T> game(board, players, ui);
    game.run();
}
 
void print_menu() {
    cout << "\n==============================\n"
              << "   FCAI Board Games Menu\n"
              << "==============================\n"
              << "1.  SUS\n"
              << "2.  Four-in-a-row\n"
              << "3.  5 x 5 Tic-Tac-Toe\n"
              << "4.  Word Tic-Tac-Toe\n"
              << "5.  Misere Tic-Tac-Toe\n"
              << "6.  Diamond Tic-Tac-Toe\n"
              << "7.  4 x 4 Tic-Tac-Toe\n"
              << "8.  Pyramid Tic-Tac-Toe\n"
              << "9.  Numerical Tic-Tac-Toe\n"
              << "10. Obstacles Tic-Tac-Toe\n"
              << "11. Memory Tic-Tac-Toe\n"
              << "0.  Exit\n"
              << "Choose a game: ";
}
 
int main() {
    while (true) {
        print_menu();
 
        int choice;
        if (!(cin >> choice)) {
            if (cin.eof()) break;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter a number.\n";
            continue;
        }
 
        if (choice == 0) break;
 
        try {
            switch (choice) {
            case 1:  play_game<char, SUSBoard, SUSConsoleUI>();                  break;
            case 2:  play_game<char, FourInRowBoard, FourInRowConsoleUI>();      break;
            case 3:  play_game<char, FiveByFiveBoard, FiveByFiveConsoleUI>();    break;
            case 4:  play_game<char, WordBoard, WordConsoleUI>();                break;
            case 5:  play_game<char, MisereBoard, MisereConsoleUI>();            break;
            case 6:  play_game<char, DiamondBoard, DiamondUI>();                 break;
            case 7:  play_game<char, FourByFourBoard, FourByFourConsoleUI>();    break;
            case 8:  play_game<char, PyramidBoard, PyramidUI>();                 break;
            case 9:  play_game<int, NumericalBoard, NumericalConsoleUI>();       break;
            case 10: play_game<char, ObstaclesBoard, ObstaclesConsoleUI>();      break;
            case 11: play_game<char, MemoryBoard, MemoryConsoleUI>();            break;
            default:
                cout << "Invalid choice. Try again.\n";
                break;
            }
        }
        catch (const InputClosed&) { 
            cout << "\nInput closed. Exiting.\n";
            break;
        }
    }
 
    cout << "Goodbye!\n";
    return 0;
}
 
