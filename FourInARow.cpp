#include "FourInARow.h"
#include <algorithm>
#include <iostream>
#include <limits>

FourInARowBoard::FourInARowBoard() : bgf::Board<char>(6, 7, ' ') {}

bool FourInARowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (col < 0 || col >= 7) return false;

    // بننزل لأول صف فاضي من تحت في العمود ده
    for (int r = 5; r >= 0; --r) {
        if (board[r][col] == ' ') {
            board[r][col] = sym;
            n_moves++;
            return true;
        }
    }
    return false; // العمود مليان
}

bool FourInARowBoard::check_win_for_symbol(char sym) const {
    // Horizontal
    for (int r = 0; r < 6; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == sym && board[r][c+1] == sym &&
                board[r][c+2] == sym && board[r][c+3] == sym)
                return true;
        }
    }
    // Vertical
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 7; ++c) {
            if (board[r][c] == sym && board[r+1][c] == sym &&
                board[r+2][c] == sym && board[r+3][c] == sym)
                return true;
        }
    }
    // Diagonal down-right
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == sym && board[r+1][c+1] == sym &&
                board[r+2][c+2] == sym && board[r+3][c+3] == sym)
                return true;
        }
    }
    // Diagonal up-right
    for (int r = 3; r < 6; ++r) {
        for (int c = 0; c < 4; ++c) {
            if (board[r][c] == sym && board[r-1][c+1] == sym &&
                board[r-2][c+2] == sym && board[r-3][c+3] == sym)
                return true;
        }
    }
    return false;
}

bool FourInARowBoard::is_win(const bgf::Player<char>& player) const {
    return check_win_for_symbol(player.get_symbol());
}

bool FourInARowBoard::is_draw(const bgf::Player<char>& /*player*/) const {
    return (n_moves == 42 && !check_win_for_symbol('X') && !check_win_for_symbol('O'));
}

std::vector<bgf::Move<char>> FourInARowBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int c = 0; c < 7; ++c) {
        if (board[0][c] == ' ') {
            // بنجيب أقل صف فاضي في العمود
            for (int r = 5; r >= 0; --r) {
                if (board[r][c] == ' ') {
                    moves.emplace_back(r, c, symbol);
                    break;
                }
            }
        }
    }
    return moves;
}

std::unique_ptr<bgf::Board<char>> FourInARowBoard::clone() const {
    return std::make_unique<FourInARowBoard>(*this);
}

int FourInARowBoard::evaluate_board(char mySymbol, char oppSymbol) const {
    int score = 0;

    // تفضيل العمود اللي في النص (أفضل استراتيجية في Connect 4)
    for (int r = 0; r < 6; ++r) {
        if (board[r][3] == mySymbol) score += 3;
    }

    auto score_window = [&](char a, char b, char c, char d) {
        int myCount = 0, oppCount = 0, emptyCount = 0;
        for (char ch : {a, b, c, d}) {
            if (ch == mySymbol) myCount++;
            else if (ch == oppSymbol) oppCount++;
            else emptyCount++;
        }
        if (myCount == 4) score += 100;
        else if (myCount == 3 && emptyCount == 1) score += 5;
        else if (myCount == 2 && emptyCount == 2) score += 2;
        if (oppCount == 3 && emptyCount == 1) score -= 4;
    };

    // Horizontal
    for (int r = 0; r < 6; ++r)
        for (int c = 0; c < 4; ++c)
            score_window(board[r][c], board[r][c+1], board[r][c+2], board[r][c+3]);

    // Vertical
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 7; ++c)
            score_window(board[r][c], board[r+1][c], board[r+2][c], board[r+3][c]);

    // Diagonal down-right
    for (int r = 0; r < 3; ++r)
        for (int c = 0; c < 4; ++c)
            score_window(board[r][c], board[r+1][c+1], board[r+2][c+2], board[r+3][c+3]);

    // Diagonal up-right
    for (int r = 3; r < 6; ++r)
        for (int c = 0; c < 4; ++c)
            score_window(board[r][c], board[r-1][c+1], board[r-2][c+2], board[r-3][c+3]);

    return score;
}

FourInARowSmartPlayer::FourInARowSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {}

int FourInARowSmartPlayer::minimax(FourInARowBoard& board, int depth, int alpha, int beta, bool isMaximizing, char mySymbol, char oppSymbol) {
    if (board.check_win_for_symbol(mySymbol)) return 10000 + depth;
    if (board.check_win_for_symbol(oppSymbol)) return -10000 - depth;

    auto moves = board.get_valid_moves(isMaximizing ? mySymbol : oppSymbol);
    if (moves.empty() || depth == 0) {
        return board.evaluate_board(mySymbol, oppSymbol);
    }

    if (isMaximizing) {
        int maxEval = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            auto nextBoard = board.clone();
            auto* fNext = dynamic_cast<FourInARowBoard*>(nextBoard.get());
            fNext->update_board(move);
            int eval = minimax(*fNext, depth - 1, alpha, beta, false, mySymbol, oppSymbol);
            maxEval = std::max(maxEval, eval);
            alpha = std::max(alpha, eval);
            if (beta <= alpha) break;
        }
        return maxEval;
    } else {
        int minEval = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            auto nextBoard = board.clone();
            auto* fNext = dynamic_cast<FourInARowBoard*>(nextBoard.get());
            fNext->update_board(move);
            int eval = minimax(*fNext, depth - 1, alpha, beta, true, mySymbol, oppSymbol);
            minEval = std::min(minEval, eval);
            beta = std::min(beta, eval);
            if (beta <= alpha) break;
        }
        return minEval;
    }
}

std::optional<bgf::Move<char>> FourInARowSmartPlayer::choose_move() {
    auto* fBoard = dynamic_cast<FourInARowBoard*>(this->get_board());
    if (!fBoard) return std::nullopt;

    char mySymbol = this->get_symbol();
    char oppSymbol = (mySymbol == 'X') ? 'O' : 'X';

    auto moves = fBoard->get_valid_moves(mySymbol);
    if (moves.empty()) return std::nullopt;

    bgf::Move<char> bestMove = moves[0];
    int bestVal = std::numeric_limits<int>::min();

    for (const auto& move : moves) {
        auto nextBoard = fBoard->clone();
        auto* fNext = dynamic_cast<FourInARowBoard*>(nextBoard.get());
        fNext->update_board(move);
        int moveVal = minimax(*fNext, 4, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false, mySymbol, oppSymbol);
        if (moveVal > bestVal) {
            bestVal = moveVal;
            bestMove = move;
        }
    }
    return bestMove;
}

FourInARowUI::FourInARowUI() : bgf::ConsoleUI<char>("Welcome to Four-in-a-row!") {}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FourInARowUI::setup_players() {
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;
    std::array<char, 2> symbols = {'X', 'O'};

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
            players[i] = std::make_shared<FourInARowSmartPlayer>(name, symbols[i]);
        } else {
            players[i] = std::make_shared<bgf::Player<char>>(name, symbols[i], bgf::PlayerType::HUMAN);
        }
    }
    return players;
}

std::optional<bgf::Move<char>> FourInARowUI::get_human_move(const bgf::Player<char>& player) {
    int col;
    std::cout << player.get_name() << " (" << player.get_symbol() << "), enter column (0-6): ";
    if (!(std::cin >> col)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(0, col, player.get_symbol());
}
