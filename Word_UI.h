#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>

class Word_SmartAI : public bgf::Player<char> {
private:
    int minimax(bgf::Board<char>& sim_board, int depth, bool is_maximizing) const;

public:
    Word_SmartAI(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class Word_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Word_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
