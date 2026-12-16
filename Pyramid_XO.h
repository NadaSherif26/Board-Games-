#pragma once
#include"BoardGame_Framework.h"
class PyramidBoard : public bgf::Board<char>
{
private:

    static constexpr char BLANK = ' ';
    bool is_valid_cell(int row, int col)const;

public:

    PyramidBoard();

    bool update_board(const bgf::Move<char>& move) override;

    bool undo_move(const bgf::Move<char>& move) override;

    bool is_win(const bgf::Player<char>& player) const override;

    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};

class PyramidSmartPlayer : public bgf::Player<char>
{
private:

    char opponent_symbol() const;
    int evaluate_board(const bgf::Board<char>& current_board) const;
    int minimax(bgf::Board<char>& sim_board, int depth, bool maximizing) const;

public:

    PyramidSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
};
class PyramidConsoleUI : public bgf::ConsoleUI<char>
{
public:
    PyramidConsoleUI();

    void display_board_matrix(
        const std::vector<std::vector<char>>& matrix
    ) const override;

    std::array<std::shared_ptr<bgf::Player<char>>, 2>
        setup_players() override;

    std::optional<bgf::Move<char>>
        get_human_move(const bgf::Player<char>& player) override;
};
