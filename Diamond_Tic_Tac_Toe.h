#pragma once 
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

constexpr int  DIAMOND_GRID_SIZE  = 5 ;
constexpr char DIAMOND_EMPTY_CELL = ' ' ;

class Diamond_Tic_Tac_Toe_Board : public bgf::Board<char>{
    private:
    static constexpr char BLANK = ' ' ;

    public:
    Diamond_Tic_Tac_Toe_Board() ;
    bool update_board(const bgf::Move<char>& move) override ;
    bool is_win(const bgf::Player<char>& player) const override ;
    bool is_draw(const bgf::Player<char>& player) const override ;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};

// Diamond_Tic_Tac_Toe_ConsoleUI 

class Diamond_Tic_Tac_Toe_ConsoleUI : public bgf::ConsoleUI<char>{
    public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
    void display_board_matrix(const std::vector<std::vector<char>>& matrix) const override ;
};

// Diamond_Tic_Tac_Toe_AI

class Diamond_Tic_Tac_Toe_AI : public bgf::Player<char>{
    private:
    int minimax(std::vector<std::vector<char>>& board,
                const std::vector<bgf::Move<char>>& moves,
                char current_symbol, int depth, int max_depth) ;

    int evaluate_board(const std::vector<std::vector<char>>& board) ;

    public:
    Diamond_Tic_Tac_Toe_AI(std::string name, char symbol) ;
    std::optional<bgf::Move<char>> choose_move() override ;
};