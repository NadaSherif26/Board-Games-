#include "Word_UI.h"
#include "Word_Board.h"
#include <algorithm>
#include <cctype>
#include <iostream>
#include <limits>
#include <random>
#include <utility>

Word_SmartAI::Word_SmartAI(std::string name, char symbol)
    : bgf::Player<char>(std::move(name), symbol, bgf::PlayerType::AI) {
}

int Word_SmartAI::minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const {
    bgf::Player<char> probe(this->name, this->symbol, bgf::PlayerType::AI);

    if (sim_board.is_win(probe)) {
        return is_maximizing ? (-10 + depth) : (10 - depth);
    }
    if (sim_board.is_draw(probe) || depth >= 4) {
        return 0;
    }

    auto empty_cells = sim_board.get_valid_moves('A');
    if (empty_cells.empty()) {
        return 0;
    }

    if (is_maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& cell : empty_cells) {
            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                bgf::Move<char> cand(cell.get_x(), cell.get_y(), ch);
                if (!sim_board.update_board(cand)) continue;
                int score = minimax(sim_board, depth + 1, false);
                sim_board.undo_move(cand);
                best = std::max(best, score);
            }
        }
        return best;
    }
    else {
        int best = std::numeric_limits<int>::max();
        for (const auto& cell : empty_cells) {
            for (char ch = 'A'; ch <= 'Z'; ++ch) {
                bgf::Move<char> cand(cell.get_x(), cell.get_y(), ch);
                if (!sim_board.update_board(cand)) continue;
                int score = minimax(sim_board, depth + 1, true);
                sim_board.undo_move(cand);
                best = std::min(best, score);
            }
        }
        return best;
    }
}

std::optional<bgf::Move<char>> Word_SmartAI::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();
    if (!current_board) return std::nullopt;

    std::unique_ptr<bgf::Board<char>> sim_board = current_board->clone();
    if (!sim_board) return std::nullopt;

    auto empty_cells = sim_board->get_valid_moves('A');
    if (empty_cells.empty()) return std::nullopt;

    bgf::Player<char> probe(this->name, this->symbol, bgf::PlayerType::AI);
    int best_score = std::numeric_limits<int>::min();
    std::optional<bgf::Move<char>> best_move = std::nullopt;

    for (const auto& cell : empty_cells) {
        for (char ch = 'A'; ch <= 'Z'; ++ch) {
            bgf::Move<char> cand(cell.get_x(), cell.get_y(), ch);
            if (!sim_board->update_board(cand)) continue;

            if (sim_board->is_win(probe)) {
                sim_board->undo_move(cand);
                return cand;
            }

            int score = minimax(*sim_board, 0, false);
            sim_board->undo_move(cand);

            if (score > best_score) {
                best_score = score;
                best_move = cand;
            }
        }
    }

    if (!best_move) {
        return bgf::Move<char>(empty_cells.front().get_x(), empty_cells.front().get_y(), 'E');
    }

    return best_move;
}

Word_ConsoleUI::Word_ConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> Word_ConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char placeholder_symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<char>>(name, placeholder_symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<Word_SmartAI>(name, placeholder_symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, placeholder_symbol, bgf::PlayerType::HUMAN);
        }
    };

    return {
        create_player("Player 1", 'A'),
        create_player("Player 2", 'B')
    };
}

std::optional<bgf::Move<char>> Word_ConsoleUI::get_human_move(const bgf::Player<char>& player) {
    if (player.get_type() == bgf::PlayerType::RANDOM) {
        static std::mt19937 rng{ std::random_device{}() };
        std::uniform_int_distribution<char> letter_dist('A', 'Z');
        const bgf::Board<char>* b = player.get_board_ptr();
        if (!b) return std::nullopt;
        auto moves = b->get_valid_moves(letter_dist(rng));
        if (moves.empty()) return std::nullopt;
        std::uniform_int_distribution<int> idx_dist(0, static_cast<int>(moves.size()) - 1);
        return moves[idx_dist(rng)];
    }

    int x, y;
    char ch;

    std::cout << "\n" << player.get_name() << ", enter row (0-2), col (0-2), and letter (A-Z): ";
    while (!(std::cin >> x >> y >> ch) || x < 0 || x > 2 || y < 0 || y > 2 || !std::isalpha(static_cast<unsigned char>(ch))) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Enter row (0-2), col (0-2), and a letter (A-Z): ";
    }

    return bgf::Move<char>(x, y, static_cast<char>(std::toupper(static_cast<unsigned char>(ch))));
}
