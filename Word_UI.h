#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>

class Word_ConsoleUI : public bgf::ConsoleUI<char> {
public:
    Word_ConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};