#include "FiveByFive_UI.h"
#include "FiveByFive_Board.h"
#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

FiveByFive_SmartAI::FiveByFive_SmartAI(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

char FiveByFive_SmartAI::opponent_symbol() const {
    return (this->symbol == 'X') ? 'O' : 'X';
}

int FiveByFive_SmartAI::evaluate_board(const bgf::Board<char>& board) const {
    const auto* fbf_board = dynamic_cast<const FiveByFive_Board*>(&board);
    char opp_sym = opponent_symbol();

    if (fbf_board) {
        int my_seq = fbf_board->count_three_in_a_row(this->symbol);
        int opp_seq = fbf_board->count_three_in_a_row(opp_sym);
        return (my_seq - opp_seq) * 100;
    }

    int score = 0;
    const auto& mat = board.get_board_matrix();
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j <= 2; ++j) {
            int my_c = (mat[i][j] == this->symbol) + (mat[i][j + 1] == this->symbol) + (mat[i][j + 2] == this->symbol);
            int op_c = (mat[i][j] == opp_sym) + (mat[i][j + 1] == opp_sym) + (mat[i][j + 2] == opp_sym);
            if (my_c == 3) score += 100;
            if (op_c == 3) score -= 100;
        }
    }
    return score;
}

int FiveByFive_SmartAI::minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing, char turn_sym) const {
    bgf::Player<char> self_probe(this->name, this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim_board.is_win(self_probe)) return 100000 - depth;
    if (sim_board.is_win(opp_probe)) return -100000 + depth;
    if (sim_board.is_draw(self_probe)) return 0;

    auto moves = sim_board.get_valid_moves(turn_sym);
    if (moves.empty() || depth >= 5) {
        return evaluate_board(sim_board);
    }

    char next_sym = (turn_sym == 'X') ? 'O' : 'X';

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& move : moves) {
            if (!sim_board.update_board(move)) continue;
            int val = minimax(sim_board, depth + 1, alpha, beta, false, next_sym);
            sim_board.undo_move(move);
            best = std::max(best, val);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& move : moves) {
            if (!sim_board.update_board(move)) continue;
            int val = minimax(sim_board, depth + 1, alpha, beta, true, next_sym);
            sim_board.undo_move(move);
            best = std::min(best, val);
            beta = std::min(beta, best);
            if (beta <= alpha) break;
        }
        return best;
    }
}

std::optional<bgf::Move<char>> FiveByFive_SmartAI::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = current_board->clone();
    if (!sim_board) return std::nullopt;

    auto moves = sim_board->get_valid_moves(this->symbol);
    if (moves.empty()) return std::nullopt;

    char next_sym = opponent_symbol();
    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = moves.front();

    for (const auto& move : moves) {
        if (!sim_board->update_board(move)) continue;
        int score = minimax(*sim_board, 0, std::numeric_limits<int>::min(), std::numeric_limits<int>::max(), false, next_sym);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

FiveByFive_ConsoleUI::FiveByFive_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFive_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<FiveByFive_SmartAI>(name, symbol);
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

std::optional<bgf::Move<char>> FiveByFive_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    std::cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter x and y (0 to 4): ";

    while (!(std::cin >> x >> y) || x < 0 || x > 4 || y < 0 || y > 4) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter two numbers between 0 and 4: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
