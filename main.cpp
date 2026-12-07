#include "BoardGame_Framework.h"
#include "Numerical_TTT.h"
#include "InfinityTicTacToe.h"
#include "memory_tic_tac_toe.h"

#include <iostream>
#include <limits>
#include <memory>

// ================= GAME FUNCTIONS =================

void play_numerical() {
    auto ui = std::make_shared<NumericalConsoleUI>();
    auto board = std::make_shared<NumericalBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity() {
    auto ui = std::make_shared<InfinityUI>();
    auto board = std::make_shared<InfinityBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<MemoryBoard>();

    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

// ================= MAIN MENU =================

int main() {
    while (true) {
        std::cout << "\n================================\n"
                  << "       GAMECRAFT GAME MENU\n"
                  << "================================\n"
                  << "1. Numerical Tic-Tac-Toe\n"
                  << "2. Infinity Tic-Tac-Toe\n"
                  << "3. Memory Tic-Tac-Toe\n"
                  << "0. Exit\n"
                  << "================================\n"
                  << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(),
                '\n'
            );

            std::cout << "Invalid input. Please enter a number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Thank you for playing Gamecraft!\n";
            break;
        }

        switch (choice) {
        case 1:
            play_numerical();
            break;

        case 2:
            play_infinity();
            break;

        case 3:
            play_memory();
            break;

        default:
            std::cout << "Invalid choice. Please try again.\n";
            break;
        }
    }

    return 0;
}
