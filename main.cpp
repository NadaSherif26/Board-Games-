#include "BoardGame_Framework.h"
#include "Misere_Tic_Tac_Toe.h"
#include "Diamond_Tic_Tac_Toe.h"
#include "InfinityXO.h"
#include "Memory_XO.h"
#include "FiveByFive_Board.h"
#include "FiveByFive_UI.h"
#include "Word_Board.h"
#include "Word_UI.h"
#include "FourByFour.h"
#include "Pyramid_XO.h"
#include "Numerical_XO.h"
#include "SUS_Game.h"
#include "FourInARow.h"
#include <iostream>
#include <limits>
#include <memory>

void play_five_by_five() {
    auto ui = std::make_shared<FiveByFive_ConsoleUI>();
    auto board = std::make_shared<FiveByFive_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_word_xo() {
    auto ui = std::make_shared<Word_ConsoleUI>();
    auto board = std::make_shared<Word_Board>("dic.txt");
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_misere_xo() {
    auto ui = std::make_shared<Misere_Tic_Tac_Toe_ConsoleUI>();
    auto board = std::make_shared<Misere_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_diamond_xo() {
    auto ui = std::make_shared<Diamond_Tic_Tac_Toe_ConsoleUI>();
    auto board = std::make_shared<Diamond_Tic_Tac_Toe_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_by_four() {
    auto ui = std::make_shared<FourByFourConsoleUI>();
    auto board = std::make_shared<FourByFourBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_pyramid() {
    auto ui = std::make_shared<PyramidConsoleUI>();
    auto board = std::make_shared<PyramidBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_numerical() {
    auto ui = std::make_shared<NumericalUI>();
    auto board = std::make_shared<NumericalBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<int> game(board, players, ui);
    game.run();
}

void play_infinity_xo() {
    auto ui = std::make_shared<InfinityXOUI>();
    auto board = std::make_shared<InfinityXOBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);

    try {
        game.run();
    }
    catch (const InfinityXOQuit&) {
        std::cout << "\nReturning to main menu...\n";
    }
}

void play_memory() {
    auto ui = std::make_shared<MemoryConsoleUI>();
    auto board = std::make_shared<Memory_Board>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_sus() {
    auto ui = std::make_shared<SUSUI>();
    auto board = std::make_shared<SUSBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

void play_four_in_a_row() {
    auto ui = std::make_shared<FourInARowUI>();
    auto board = std::make_shared<FourInARowBoard>();
    auto players = ui->setup_players();

    bgf::GameEngine<char> game(board, players, ui);
    game.run();
}

int main() {
    while (true) {
        std::cout << "\n==============================\n"
            << "   FCAI Board Games Menu\n"
            << "==============================\n"
            << "1. SUS\n"
            << "2. Four-in-a-row\n"
            << "3. 5x5 Tic-Tac-Toe\n"
            << "4. Word Tic-Tac-Toe\n"
            << "5. Misere Tic-Tac-Toe\n"
            << "6. Diamond Tic-Tac-Toe\n"
            << "7. Four By Four Tic-Tac-Toe\n"
            << "8. Pyramid Tic-Tac-Toe\n"
            << "9. Numerical Tic-Tac-Toe\n"
            << "11. Infinity Tic-Tac-Toe\n"
            << "13. Memory Tic-Tac-Toe\n"
            << "0. Exit\n"
            << "Choose a game: ";

        int choice;

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) break;
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            continue;
        }

       if (choice == 0)
            break;

        switch (choice) {

        case 1:
            play_sus();
            break;

        case 2:
            play_four_in_a_row();
            break;
            
        case 3:
            play_five_by_five();
            break;

        case 4:
            play_word_xo();
            break;

        case 5:
            play_misere_xo();
            break;

        case 6:
            play_diamond_xo();
            break;

        case 7:
            play_four_by_four();
            break;

        case 8:
            play_pyramid();
            break;

        case 9:
            play_numerical();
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
