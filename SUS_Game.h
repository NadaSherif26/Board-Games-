#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <vector>
#include <string>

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
    std::unique_ptr<bgf::Board<char>> clone() const override;
    int get_s_score() const { return s_score; }
    int get_u_score() const { return u_score; }
};

class SUSSmartPlayer : public bgf::Player<char> {
private:
    int minimax(SUSBoard& board, bool isMaximizing, char mySymbol, char oppSymbol, int depth, int maxDepth);

public:
    SUSSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};

class SUSUI : public bgf::ConsoleUI<char> {
public:
    SUSUI();
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
