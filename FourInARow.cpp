#include "FourInARow.h"
#include <iostream>
#include <limits>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, ' ') {}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int c = move.get_y();
    char sym = move.get_symbol();

    if (c < 0 || c >= 7) return false;

    for (int r = 5; r >= 0; --r) {
        if (board[r][c] == ' ') {
            board[r][c] = sym;
            n_moves++;
            return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (board[r][c] != s) continue;
            if (c + 3 < 7 && board[r][c+1] == s && board[r][c+2] == s && board[r][c+3] == s) return true;
            if (r + 3 < 6 && board[r+1][c] == s && board[r+2][c] == s && board[r+3][c] == s) return true;
            if (r + 3 < 6 && c + 3 < 7 && board[r+1][c+1] == s && board[r+2][c+2] == s && board[r+3][c+3] == s) return true;
            if (r - 3 >= 0 && c + 3 < 7 && board[r-1][c+1] == s && board[r-2][c+2] == s && board[r-3][c+3] == s) return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 42 && !is_win(player));
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < 7; ++c) {
        for (int r = 5; r >= 0; --r) {
            if (board[r][c] == ' ') {
                moves.emplace_back(r, c, symbol);
                break;
            }
        }
    }
    return moves;
}

FourInARowUI::FourInARowUI() : bgf::ConsoleUI<char>(7) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = {'X', 'O'};

    display_message("=== Welcome to Four-in-a-row! (Enter -1 to quit to menu) ===");

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);

        int choice = 0;
        while (true) {
            std::cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n> ";
            if (std::cin >> choice && (choice == 1 || choice == 2)) break;
            std::cout << "Invalid choice. Enter 1 or 2: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        if (choice == 1) {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        } else {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        }
    }

    return players;
}

std::optional<bgf::Move<char>> FourInARowUI::get_human_move(const bgf::Player<char>& player) {
    int c;
    while (true) {
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter column (0-6): ";
        if (std::cin >> c) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return bgf::Move<char>(0, c, player.get_symbol());
        }
        std::cout << "Invalid input. Please enter a number from 0 to 6.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}