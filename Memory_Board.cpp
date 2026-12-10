#include "Memory_XO.h"
#include <iostream>
#include <limits>

// Memory_Board Implementation

Memory_Board::Memory_Board() :bgf::Board<char>(3, 3, BLANK) {

}

bool Memory_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    char c = move.get_symbol();

    if (in_bounds(x, y) && get_cell(x, y) == BLANK) {
        board[x][y] = c;
        n_moves++;

        return true;
    }

    return false;
}

bool Memory_Board::is_win(const bgf::Player<char>& player) const {
    char c = player.get_symbol();

    if (((board[0][0] == c) && (board[1][1] == c) && (board[2][2] == c)) || ((board[0][2] == c) && (board[1][1] == c) && (board[2][0] == c))) {
        return true;
    }

    for (int i = 0; i < 3; i++) {
        if ((board[i][0] == c) && (board[i][1] == c) && (board[i][2] == c)) {
            return true;
        }
    }

    for (int i = 0; i < 3; i++) {
        if ((board[0][i] == c) && (board[1][i] == c) && (board[2][i] == c)) {
            return true;
        }
    }

    return false;
}

bool Memory_Board::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_win(player));
}

std::vector<bgf::Move<char>> Memory_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}

std::vector<std::vector<char>> Memory_Board::get_display_matrix() const {
    std::vector<std::vector<char>> display_board = board;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (display_board[i][j] != BLANK) {
                display_board[i][j] = HIDDEN_MARK;
            }
        }
    }
    return display_board;
}

// MemoryConsoleUI Implementation

MemoryConsoleUI::MemoryConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType MemoryConsoleUI::prompt_player_type(const std::string& label) {
    std::cout << "Choose " << label << " type:\n"
        << "1. Human\n"
        << "2. Random Computer\n> ";

    int choice = 1;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }

    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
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
        << "), enter x and y (0 to 2): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
