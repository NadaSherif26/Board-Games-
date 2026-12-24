
#pragma once

#include "BoardGame_Framework.h"
#include <deque>
#include <utility>
#include <vector>
#include <array>
#include <memory>
#include <optional>
#include <string>

class InfinityXOBoard : public bgf::Board<char> {
private:
    std::deque<std::pair<int, int>> x_moves;
    std::deque<std::pair<int, int>> o_moves;

public:
    InfinityXOBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

 
    std::optional<bgf::Move<char>> get_smart_move(char symbol) const;
};

class InfinityXOSmartPlayer : public bgf::Player<char> {
public:
    InfinityXOSmartPlayer(const std::string& name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class InfinityXOQuit {};

class InfinityXOUI : public bgf::ConsoleUI<char> {
public:
    InfinityXOUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;

    std::optional<bgf::Move<char>> get_human_move(
        const bgf::Player<char>& player
    ) override;
};
