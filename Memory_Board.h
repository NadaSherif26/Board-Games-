#pragma once

#include "BoardGame_Framework.h"
#include <vector>

class Memory_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ' ;
    static constexpr char HIDDEN_MARK = '@' ;

public:
    Memory_Board();

    bool update_board(const bgf::Move<char>& move) override ;
    bool is_win(const bgf::Player<char>& player) const override ;
    bool is_draw(const bgf::Player<char>& player) const override ;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
    std::vector<std::vector<char>> get_display_matrix() const override ;
};
