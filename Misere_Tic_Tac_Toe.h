#pragma once 
#include "BoardGame_Framework.h" 

// Misere_Tic_Tac_Toe_Board 

class Misere_Tic_Tac_Toe_Board : public bgf::Board<char> {
    private:
    static constexpr char BLANK = ' ' ;
    public:
    Misere_Tic_Tac_Toe_Board() ;
    bool update_board(const bgf::Move<char>& move) override ;
    bool is_win(const bgf::Player<char>& player) const override ;
    bool is_lose(const bgf::Player<char>& player) const override ;
    bool is_draw(const bgf::Player<char>& player) const override ;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override ;
};

class Misere_Tic_Tac_Toe_AI : public bgf::Player<char> {
private:
    int minimax(std::vector<std::vector<char>>& board, char current_symbol, int depth) ;

public:
    Misere_Tic_Tac_Toe_AI(std::string name, char symbol) ;
    std::optional<bgf::Move<char>> choose_move() override ;
};

// Misere_Tic_Tac_Toe_ConsoleUI 

class Misere_Tic_Tac_Toe_ConsoleUI : public bgf::ConsoleUI<char>{
    public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override ;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override ;
};