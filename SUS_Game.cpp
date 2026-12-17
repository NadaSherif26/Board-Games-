#include "SUS_Game.h"
#include <iostream>
#include <limits>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, ' ') {}

int SUSBoard::count_sus_sequences() const {
    int count = 0;
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') count++;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') count++;
    }
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') count++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') count++;
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != ' ') return false;

    int before = count_sus_sequences();
    board[r][c] = sym;
    n_moves++;
    int after = count_sus_sequences();

    int gained = after - before;
    if (gained > 0) {
        if (sym == 'S') s_score += gained;
        else if (sym == 'U') u_score += gained;
    }
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    if (player.get_symbol() == 'S') return s_score > u_score;
    return u_score > s_score;
}

bool SUSBoard::is_draw(const bgf::Player<char>&) const {
    return (n_moves == 9 && s_score == u_score);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 3; ++c)
            if (board[r][c] == ' ') moves.emplace_back(r, c, symbol);
    return moves;
}

SUSUI::SUSUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = {'S', 'U'};

    display_message("=== Welcome to SUS Game! ===");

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

std::optional<bgf::Move<char>> SUSUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    while (true) {
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0 to 2): ";
        if (std::cin >> r >> c) return bgf::Move<char>(r, c, player.get_symbol());
        std::cout << "Invalid input. Please enter two numbers.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}