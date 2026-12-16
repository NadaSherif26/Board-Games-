#include "Word_Board.h"
#include <cctype>
#include <fstream>

Word_Board::Word_Board(const std::string& dict_file)
    : bgf::Board<char>(3, 3, BLANK) {
    load_dictionary(dict_file);
}

std::string Word_Board::to_upper(std::string s) {
    for (char& ch : s) {
        ch = static_cast<char>(std::toupper(static_cast<unsigned char>(ch)));
    }
    return s;
}

void Word_Board::load_dictionary(const std::string& filename) {
    std::ifstream in(filename);
    std::string word;
    while (in >> word) {
        word = to_upper(word);
        if (word.size() == 3) {
            dictionary.insert(word);
        }
    }
}

bool Word_Board::is_valid_word(const std::string& word) const {
    if (word.size() != 3) {
        return false;
    }
    for (char ch : word) {
        if (ch == BLANK || !std::isalpha(static_cast<unsigned char>(ch))) {
            return false;
        }
    }
    return dictionary.find(to_upper(word)) != dictionary.end();
}

bool Word_Board::has_any_valid_word() const {
    for (int i = 0; i < 3; ++i) {
        std::string row_word = { board[i][0], board[i][1], board[i][2] };
        std::string col_word = { board[0][i], board[1][i], board[2][i] };
        if (is_valid_word(row_word) || is_valid_word(col_word)) {
            return true;
        }
    }

    std::string diag1 = { board[0][0], board[1][1], board[2][2] };
    std::string diag2 = { board[0][2], board[1][1], board[2][0] };

    return is_valid_word(diag1) || is_valid_word(diag2);
}

bool Word_Board::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char letter = static_cast<char>(std::toupper(static_cast<unsigned char>(move.get_symbol())));

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    if (!std::isalpha(static_cast<unsigned char>(letter))) {
        return false;
    }

    board[x][y] = letter;
    ++n_moves;
    return true;
}

bool Word_Board::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || n_moves <= 0) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool Word_Board::is_win(const bgf::Player<char>& player) const {
    (void)player;
    return has_any_valid_word();
}

bool Word_Board::is_draw(const bgf::Player<char>& player) const {
    return (n_moves == 9 && !is_win(player));
}

std::unique_ptr<bgf::Board<char>> Word_Board::clone() const {
    return std::make_unique<Word_Board>(*this);
}

std::vector<bgf::Move<char>> Word_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    char letter = std::isalpha(static_cast<unsigned char>(symbol))
        ? static_cast<char>(std::toupper(static_cast<unsigned char>(symbol)))
        : 'A';

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, letter);
            }
        }
    }
    return moves;
}
