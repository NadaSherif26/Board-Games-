#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>

class SUSBoard : public bgf::Board<char> {
private:
    int s_score = 0;
    int u_score = 0;
    int count_sus_sequences() const;

public:
    SUSBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    int get_s_score() const { return s_score; }
    int get_u_score() const { return u_score; }
};

class SUSUI : public bgf::ConsoleUI<char> {
public:
    SUSUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};