#include "BoardGame_Framework.h"
#include "Misere_Tic_Tac_Toe.h" 
#include "InfinityXO.h"
#include "Memory_XO.h"
#include <iostream>
#include <limits>

void play_misere_xo(){
    auto ui = std::make_shared<Misere_Tic_Tac_Toe_ConsoleUI>();
    auto board = std::make_shared<Misere_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityXOUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<Memory_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "5. Misere Tic-Tac-Toe\n"
            << "11. Infinity Tic-Tac-Toe\n"
            << "13. Memory Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        if (choice == 0) break;

        switch (choice) {
            case 5:
                play_misere_xo();
                break;
            case 11:
                play_infinity_xo();
                break;
            case 13:
                play_memory();
                break;

            default:
                std::cout << "Invalid choice. Try again.\n";
                break;
            }
        }
    return 0;
}