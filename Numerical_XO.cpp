#include "Numerical_XO.h"
#include <algorithm>
#include <cstdlib>

bool NumericalBoard::is_used(int number) const {
    for (const auto& row : board)
        if (std::find(row.begin(), row.end(), number) != row.end()) return true;
    return false;
}

bool NumericalBoard::has_fifteen() const {
    auto wins = [](int a, int b, int c) {
        return a != BLANK && b != BLANK && c != BLANK && a + b + c == 15;
        };
    for (int i = 0; i < 3; ++i) {
        if (wins(board[i][0], board[i][1], board[i][2])) return true;
        if (wins(board[0][i], board[1][i], board[2][i])) return true;
    }
    return wins(board[0][0], board[1][1], board[2][2])
        || wins(board[0][2], board[1][1], board[2][0]);
}

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, BLANK) {}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    const int x = move.get_x(), y = move.get_y(), number = move.get_symbol();
    const int expected_parity = (n_moves % 2 == 0) ? 1 : 0; 

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (number < 1 || number > 9 || number % 2 != expected_parity) return false;
    if (is_used(number)) return false;

    board[x][y] = number;
    ++n_moves;
    return true;
}
bool NumericalBoard::is_win(const bgf::Player<int>&) const { return has_fifteen(); }

bool NumericalBoard::is_draw(const bgf::Player<int>&) const {
    return n_moves == 9 && !has_fifteen();
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int parity_tag) const {
    std::vector<bgf::Move<int>> moves;
    for (int number = parity_tag; number <= 9; number += 2) {
        if (is_used(number)) continue;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                if (board[i][j] == BLANK) moves.emplace_back(i, j, number);
    }
    return moves;
}

int NumericalUI::read_int(const std::string& prompt) {
    std::cout << prompt;
    int value;
    while (!(std::cin >> value)) {
        if (std::cin.eof()) std::exit(0);
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Please enter a number: ";
    }
    return value;
}

std::shared_ptr<bgf::Player<int>> NumericalUI::make_player(const std::string& label, int tag) {
    const std::string name = prompt_player_name(label);
    std::cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n";
    int choice = read_int("> ");
    while (choice != 1 && choice != 2) choice = read_int("Enter 1 or 2: ");

    if (choice == 2)
        return std::make_shared<bgf::RandomPlayer<int>>(name, tag);
    return std::make_shared<bgf::Player<int>>(name, tag, bgf::PlayerType::HUMAN);
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalUI::setup_players() {
    auto first = make_player("Player 1 (odd: 1,3,5,7,9)", 1);
    auto second = make_player("Player 2 (even: 2,4,6,8)", 2);
    return { first, second };
}

std::optional<bgf::Move<int>> NumericalUI::get_human_move(const bgf::Player<int>& player) {
    std::cout << player.get_name() << "'s turn. Available numbers:";
    for (int n = player.get_symbol(); n <= 9; n += 2) {
        bool used = false;
        for (const auto& row : player.get_board_ptr()->get_board_matrix())
            used = used || std::find(row.begin(), row.end(), n) != row.end();
        if (!used) std::cout << ' ' << n;
    }
    std::cout << '\n';
    const int row = read_int("Row (0-2): ");
    const int col = read_int("Column (0-2): ");
    const int number = read_int("Number: ");
    return bgf::Move<int>(row, col, number);
}

void NumericalUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    const std::string line = "   -------------";

    std::cout << "\n     0   1   2\n" << line << '\n';
    for (int i = 0; i < 3; ++i) {
        std::cout << ' ' << i << " |";
        for (int j = 0; j < 3; ++j) {
            const char cell = matrix[i][j] == BLANK ? ' ' : static_cast<char>('0' + matrix[i][j]);
            std::cout << ' ' << cell << " |";
        }
        std::cout << '\n' << line << '\n';
    }
}
