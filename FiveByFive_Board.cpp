#include "FiveByFive_Board.h"

FiveByFive_Board::FiveByFive_Board()
    : bgf::Board<char>(5, 5, BLANK) {
}

bool FiveByFive_Board::update_board(const bgf::Move<char>& move) {
    if (n_moves >= MAX_MOVES) {
        return false;
    }

    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool FiveByFive_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || n_moves <= 0) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

int FiveByFive_Board::count_three_in_a_row(char symbol) const {
    int count = 0;

    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i][j + 1] == symbol && board[i][j + 2] == symbol) {
                ++count;
            }
        }
    }

    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (board[i][j] == symbol && board[i + 1][j] == symbol && board[i + 2][j] == symbol) {
                ++count;
            }
        }
    }

    for (int i = 0; i <= 2; ++i) {
        for (int j = 0; j <= 2; ++j) {
            if (board[i][j] == symbol && board[i + 1][j + 1] == symbol && board[i + 2][j + 2] == symbol) {
                ++count;
            }
        }
    }

    for (int i = 0; i <= 2; ++i) {
        for (int j = 2; j < 5; ++j) {
            if (board[i][j] == symbol && board[i + 1][j - 1] == symbol && board[i + 2][j - 2] == symbol) {
                ++count;
            }
        }
    }

    return count;
}

bool FiveByFive_Board::is_win(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) {
        return false;
    }

    char current_sym = player.get_symbol();
    char opp_sym = (current_sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(current_sym) > count_three_in_a_row(opp_sym);
}

bool FiveByFive_Board::is_lose(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) {
        return false;
    }

    char current_sym = player.get_symbol();
    char opp_sym = (current_sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(current_sym) < count_three_in_a_row(opp_sym);
}

bool FiveByFive_Board::is_draw(const bgf::Player<char>& player) const {
    if (n_moves < MAX_MOVES) {
        return false;
    }

    char current_sym = player.get_symbol();
    char opp_sym = (current_sym == 'X') ? 'O' : 'X';

    return count_three_in_a_row(current_sym) == count_three_in_a_row(opp_sym);
}

std::unique_ptr<bgf::Board<char>> FiveByFive_Board::clone() const {
    return std::make_unique<FiveByFive_Board>(*this);
}

std::vector<bgf::Move<char>> FiveByFive_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    if (n_moves >= MAX_MOVES) {
        return moves;
    }

    moves.reserve(MAX_MOVES - n_moves);
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
