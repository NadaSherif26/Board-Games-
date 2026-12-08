#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>

class MemoryConsoleUI : public bgf::ConsoleUI<char> {
public:
    MemoryConsoleUI() ;

    bgf::PlayerType prompt_player_type(const std::string& label) ;
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
};
