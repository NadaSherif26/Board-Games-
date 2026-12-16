#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>

class FiveByFive_SmartAI : public bgf::Player<char> {
private:
    char opponent_symbol() const;
    int evaluate_board(const bgf::Board<char>& board) const;
    int minimax(bgf::Board<char>& sim_board, int depth, int alpha, int beta, bool is_maximizing, char turn_sym) const;

public:
    FiveByFive_SmartAI(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class FiveByFive_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    FiveByFive_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
