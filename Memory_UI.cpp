#include "Memory_UI.h"
#include <iostream>
#include <limits>

MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType MemoryConsoleUI::prompt_player_type(const std::string& label) {
    std::cout << "Choose " << label << " type:\n"
        << "1. Human\n"
        << "2. Random Computer\n> " ;

    int choice = 1 ;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear() ;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n') ;
        std::cout << "Invalid choice. Enter 1 or 2: " ;
    }

    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN ;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label) ;
        bgf::PlayerType type = prompt_player_type(label) ;

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol) ;
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN) ;
        }
    };

    return {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}

std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 2): " ;

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear() ;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n') ;
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: " ;
    }

    return bgf::Move<char>(x, y, player.get_symbol()) ;
}
