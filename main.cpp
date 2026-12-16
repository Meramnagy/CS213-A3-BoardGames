#include "BoardGame_Framework.h"
#include "Numerical_Game.h"
#include "Misere_Game.h"
#include "Memory_Game.h"
#include "Misere_Game.h"
#include "DiamondTicTacToe.h"

#include <iostream>
#include <limits>
#include <memory>

template <typename T, typename BoardT, typename UIT>
void play_game() {
    auto ui = std::make_shared<UIT>();
    auto board = std::make_shared<BoardT>();
    auto players = ui->setup_players();

    bgf::GameEngine<T> game(board, players, ui);
    game.run();
}

void play_numerical() { play_game<int, NumericalBoard, NumericalConsoleUI>(); }
void play_misere()    { play_game<char, MisereBoard, MisereConsoleUI>(); }
void play_memory()    { play_game<char, MemoryBoard, MemoryConsoleUI>(); }
void play_misere()    { play_game<char, MisereBoard, MisereConsoleUI>(); }
void play_diamond()   { play_game<char, DiamondBoard, DiamondUI>(); }

void print_menu() {
    std::cout << "\n==============================\n"
              << "   FCAI Board Games Menu\n"
              << "==============================\n"
              << "1. Numerical Tic-Tac-Toe\n"
              << "2. Memory Tic-Tac-Toe\n"
              << "3. Misere Tic-Tac-Toe\n"
              << "2. Misere Tic-Tac-Toe\n"
              << "3. Memory Tic-Tac-Toe\n"
              << "4. Diamond Tic-Tac-Toe\n"
              << "0. Exit\n"
              << "Choose a game: ";
}

int main() {
    while (true) {
        print_menu();

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) break;

        try {
            switch (choice) {
            case 1: play_numerical(); break;
            case 2: play_memory();    break;
            case 3: play_misere();    break;
            case 2: play_misere();    break;
            case 3: play_memory();    break;
            case 4: play_diamond();   break;
            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
            }
        }
        catch (const InputClosed&) {
            std::cout << "\nInput closed. Exiting.\n";
            break;
        }
    }

    std::cout << "Goodbye!\n";
    return 0;
}
