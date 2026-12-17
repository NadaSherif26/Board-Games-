#include "SUS_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

SUSBoard::SUSBoard() : bgf::Board<char>(3, 3, ' ') {}

int SUSBoard::count_sus_sequences() const {
    int count = 0;
    // Rows & Cols
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == 'S' && board[i][1] == 'U' && board[i][2] == 'S') count++;
        if (board[0][i] == 'S' && board[1][i] == 'U' && board[2][i] == 'S') count++;
    }
    // Diagonals
    if (board[0][0] == 'S' && board[1][1] == 'U' && board[2][2] == 'S') count++;
    if (board[0][2] == 'S' && board[1][1] == 'U' && board[2][0] == 'S') count++;
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int r = move.get_x();
    int c = move.get_y();
    char sym = move.get_symbol();

    if (r < 0 || r >= 3 || c < 0 || c >= 3 || board[r][c] != ' ')
        return false;

    int prev_total = count_sus_sequences();
    board[r][c] = sym;
    n_moves++;
    int new_total = count_sus_sequences();

    int gained = new_total - prev_total;
    if (gained > 0) {
        if (sym == 'S') s_score += gained;
        else if (sym == 'U') u_score += gained;
    }
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (n_moves < 9) return false;
    char sym = player.get_symbol();
    if (sym == 'S') return s_score > u_score;
    return u_score > s_score;
}

bool SUSBoard::is_draw(const bgf::Player<char>& /*player*/) const {
    return (n_moves == 9 && s_score == u_score);
}

std::vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            if (board[r][c] == ' ') {
                moves.emplace_back(r, c, symbol);
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return std::make_unique<SUSBoard>(*this);
}

SUSSmartPlayer::SUSSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

int SUSSmartPlayer::minimax(SUSBoard& board, bool isMaximizing, char mySymbol, char oppSymbol, int depth, int maxDepth) {
    int myScore = (mySymbol == 'S') ? board.get_s_score() : board.get_u_score();
    int oppScore = (oppSymbol == 'S') ? board.get_s_score() : board.get_u_score();
    int eval = myScore - oppScore;

    auto moves = board.get_valid_moves(isMaximizing ? mySymbol : oppSymbol);
    if (moves.empty() || depth >= maxDepth) {
        return eval;
    }

    if (isMaximizing) {
        int bestVal = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            auto nextBoard = board.clone();
            auto* susNext = dynamic_cast<SUSBoard*>(nextBoard.get());
            susNext->update_board(move);
            int val = minimax(*susNext, false, mySymbol, oppSymbol, depth + 1, maxDepth);
            bestVal = std::max(bestVal, val);
        }
        return bestVal;
    } else {
        int bestVal = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            auto nextBoard = board.clone();
            auto* susNext = dynamic_cast<SUSBoard*>(nextBoard.get());
            susNext->update_board(move);
            int val = minimax(*susNext, true, mySymbol, oppSymbol, depth + 1, maxDepth);
            bestVal = std::min(bestVal, val);
        }
        return bestVal;
    }
}

std::optional<bgf::Move<char>> SUSSmartPlayer::choose_move() {
    auto* susBoard = dynamic_cast<SUSBoard*>(this->get_board());
    if (!susBoard) return std::nullopt;

    char mySymbol = this->get_symbol();
    char oppSymbol = (mySymbol == 'S') ? 'U' : 'S';

    auto moves = susBoard->get_valid_moves(mySymbol);
    if (moves.empty()) return std::nullopt;

    bgf::Move<char> bestMove = moves[0];
    int bestVal = std::numeric_limits<int>::min();

    for (const auto& move : moves) {
        auto nextBoard = susBoard->clone();
        auto* susNext = dynamic_cast<SUSBoard*>(nextBoard.get());
        susNext->update_board(move);
        int moveVal = minimax(*susNext, false, mySymbol, oppSymbol, 0, 4);
        if (moveVal > bestVal) {
            bestVal = moveVal;
            bestMove = move;
        }
    }
    return bestMove;
}

SUSUI::SUSUI() : bgf::ConsoleUI<char>("Welcome to SUS Game!") {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> SUSUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::array<char, 2> symbols = {'S', 'U'};

    for (int i = 0; i < 2; ++i) {
        std::string name;
        int type;
        std::cout << "Enter Player " << (i + 1) << " (" << symbols[i] << ") name: ";
        std::cin >> name;
        std::cout << "Choose type (1: Human, 2: Random Computer, 3: Smart AI): ";
        std::cin >> type;

        if (type == 2) {
            players[i] = std::make_shared<bgf::RandomPlayer<char>>(name, symbols[i]);
        } else if (type == 3) {
            players[i] = std::make_shared<SUSSmartPlayer>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> SUSUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter row and col (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
