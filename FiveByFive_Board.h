#pragma once

#include "BoardGame_Framework.h"
#include <vector>

class FiveByFive_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr int MAX_MOVES = 24;

    int count_three_in_a_row(char symbol) const;

public:
    FiveByFive_Board();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};