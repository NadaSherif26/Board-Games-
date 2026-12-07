#include "InfinityXO.h"
#include <iostream>
#include <limits>

// ==========================================
// InfinityXOBoard Implementation
// ==========================================

InfinityXOBoard::InfinityXOBoard() : bgf::Board<char>(3, 3, ' ') {}

bool InfinityXOBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(r, c) || board[r][c] != ' ') {
        return false;
    }


    board[r][c] = sym;
    n_moves++;

    auto& active_queue = (sym == 'X') ? x_moves : o_moves;
    active_queue.push_back({r, c});

    
    if (active_queue.size() > 3) {
        auto oldest = active_queue.front();
        board[oldest.first][oldest.second] = ' ';
        active_queue.pop_front();
    }

    return true;
}

bool InfinityXOBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();

   
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == sym && board[i][1] == sym && board[i][2] == sym)
            return true;
        if (board[0][i] == sym && board[1][i] == sym && board[2][i] == sym)
            return true;
    }

    
    if (board[0][0] == sym && board[1][1] == sym && board[2][2] == sym)
        return true;
    if (board[0][2] == sym && board[1][1] == sym && board[2][0] == sym)
        return true;

    return false;
}

bool InfinityXOBoard::is_draw(const bgf::Player<char>& player) const {
   
    return false;
}

std::vector<bgf::Move<char>> InfinityXOBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == ' ') {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

// ==========================================
// InfinityXOUI Implementation
// ==========================================

InfinityXOUI::InfinityXOUI() : bgf::ConsoleUI<char>(3) {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityXOUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    char symbols[2] = {'X', 'O'};

    display_message("=== Welcome to Infinity Tic-Tac-Toe! ===");

    for (int i = 0; i < 2; ++i) {
        std::string label = "Player " + std::to_string(i + 1) + " (" + symbols[i] + ")";
        std::string name = prompt_player_name(label);

        int choice = 0;
        while (true) {
            std::cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n> ";
            if (std::cin >> choice && (choice == 1 || choice == 2)) {
                break;
            }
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

std::optional<bgf::Move<char>> InfinityXOUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    while (true) {
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and col from 0 to 2): ";
        if (std::cin >> r >> c) {
            return bgf::Move<char>(r, c, player.get_symbol());
        }
        std::cout << "Invalid input. Please enter two numbers.\n";
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
}