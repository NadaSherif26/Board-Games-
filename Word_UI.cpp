#include "Word_UI.h"
#include <cctype>
#include <iostream>
#include <limits>
#include <random>

Word_ConsoleUI::Word_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Word_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char placeholder_symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);

        std::cout << "Choose " << label << " type:\n"
            << "1. Human\n"
            << "2. Random Computer\n> ";

        int choice = 1;
        while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }

        if (choice == 2) {
            return std::make_shared<bgf::RandomPlayer<char>>(name, placeholder_symbol);
        }
        return std::make_shared<bgf::Player<char>>(name, placeholder_symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1", 'A'),
        create_player("Player 2", 'B')
    };
}

std::optional<bgf::Move<char>> Word_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    if (player.get_type() == bgf::PlayerType::RANDOM) {
        static std::mt19937 rng{ std::random_device{}() };
        std::uniform_int_distribution<char> letter_dist('A', 'Z');
        const bgf::Board<char>* b = player.get_board_ptr();
        if (!b) return std::nullopt;
        auto moves = b->get_valid_moves(letter_dist(rng));
        if (moves.empty()) return std::nullopt;
        std::uniform_int_distribution<int> idx_dist(0, static_cast<int>(moves.size()) - 1);
        return moves[idx_dist(rng)];
    }

    int x, y;
    char ch;

    std::cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";
    while (!(std::cin >> x >> y >> ch) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha(static_cast<unsigned char>(ch))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and a letter (A-Z): ";
    }

    return bgf::Move<char>(x, y, static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
}