#include <iostream>
#include "Misere_Tic_Tac_Toe.h"
#include <algorithm>
#include <limits>

// Misere_Tic_Tac_Toe_Board

Misere_Tic_Tac_Toe_Board::Misere_Tic_Tac_Toe_Board() : bgf::Board<char>(3, 3, BLANK){

}

bool Misere_Tic_Tac_Toe_Board::update_board(const bgf::Move<char>& move){
    int x = move.get_x() ;
    int y = move.get_y() ;

    char c = move.get_symbol() ;

    if (in_bounds(x, y) && get_cell(x, y) == BLANK){
        board[x][y] = c ;
        n_moves++ ;

        return true ;
    }

    return false ;
}

bool Misere_Tic_Tac_Toe_Board::is_lose(const bgf::Player<char>& player)const {
    char c = player.get_symbol() ;                                                                                        
    if ((board[0][0] == c) && (board[1][1] == c) && (board[2][2] == c)){
        return true ;
    }

    if ((board[0][2] == c) && (board[1][1] == c) && (board[2][0] == c)){
        return true ;
    }

    for (int i = 0; i < 3; i++){
        if ((board[i][0] == c) && (board[i][1] == c) && (board[i][2] == c)){
        return true ;
        }
    }

    for (int i = 0; i < 3; i++){
        if ((board[0][i] == c) && (board[1][i] == c) && (board[2][i] == c)){
        return true ;
        }
    }

    return false ;
}

bool Misere_Tic_Tac_Toe_Board::is_win(const bgf::Player<char>& player)const {
    return false ;
}

bool Misere_Tic_Tac_Toe_Board::is_draw(const bgf::Player<char>& player)const {
    return (n_moves == 9) ;
}

std::vector<bgf::Move<char>> Misere_Tic_Tac_Toe_Board::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves ;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol) ;
            }
        }
    }
    return moves ;
}

// Smart AI 

Misere_Tic_Tac_Toe_AI::Misere_Tic_Tac_Toe_AI(std::string name, char symbol) : bgf::Player<char>(name, symbol, bgf::PlayerType::AI){

}

std::optional<bgf::Move<char>> Misere_Tic_Tac_Toe_AI::choose_move() {

    const bgf::Board<char>* board = this->get_board_ptr() ;

    if (board == nullptr) {
        return std::nullopt ;
    }

    auto moves = board->get_valid_moves(this->get_symbol()) ;
    auto matrix = board->get_board_matrix() ;

    if (moves.empty()) {
        return std::nullopt ;
    }

    char best_symbol = this->get_symbol() ;
    char opponent_symbol = (best_symbol == 'X') ? 'O' : 'X' ;

    int best_score = -1000 ;
    std::optional<bgf::Move<char>> best_move ;

    for (const auto& move : moves) {

        int x = move.get_x() ;
        int y = move.get_y() ;

        matrix[x][y] = best_symbol ;

        int score = minimax(matrix, opponent_symbol, 1) ;

        matrix[x][y] = ' ' ;

        if (score > best_score) {
            best_score = score ;
            best_move = move ;
        }
    }

    return best_move ;
}

int Misere_Tic_Tac_Toe_AI::minimax(std::vector<std::vector<char>>& board, char current_symbol, int depth){
    char ai_symbol = this->get_symbol() ;
    char opponent_symbol = (ai_symbol == 'X') ? 'O' : 'X' ;

    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2] &&
            board[i][0] != ' ') {

            return (board[i][0] == ai_symbol) ? -10 + depth : 10 - depth ;
        }
    }

    for (int i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i] && board[0][i] != ' '){
            return (board[0][i] == ai_symbol) ? -10 + depth : 10 - depth ;
        }
    }

    if (board[0][0] == board[1][1] && board[1][1] == board[2][2] && board[0][0] != ' '){
        return (board[0][0] == ai_symbol) ? -10 + depth : 10 - depth ;
    }

    if (board[0][2] == board[1][1] && board[1][1] == board[2][0] && board[0][2] != ' '){
        return (board[0][2] == ai_symbol) ? -10 + depth : 10 - depth;
    }

    bool empty_found = false ;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                empty_found = true ;
            }
        }
    }

    if (!empty_found) {
        return 0 ;
    }

    if (current_symbol == ai_symbol) {
        int best_score = -1000 ;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = current_symbol ;

                    int score = minimax(board, opponent_symbol, depth + 1) ;

                    board[i][j] = ' ' ;

                    best_score = std::max(best_score, score);
                }
            }
        }

        return best_score ;
    }

    else {
        int best_score = 1000 ;

        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                if (board[i][j] == ' ') {
                    board[i][j] = current_symbol ;

                    int score = minimax(board, ai_symbol, depth + 1) ;

                    board[i][j] = ' ' ;

                    best_score = std::min(best_score, score) ;
                }
            }
        }

        return best_score ;
    }
}

// Misere_Tic_Tac_Toe_ConsoleUI 

std::array<std::shared_ptr<bgf::Player<char>>, 2> Misere_Tic_Tac_Toe_ConsoleUI::setup_players(){
    std::string player1_name = prompt_player_name("Player 1 (X)") ;
    bgf::PlayerType player1_type = prompt_player_type("Player 1 (X)") ;
    std::shared_ptr<bgf::Player<char>> player1 ;
    switch(player1_type){
        case bgf::PlayerType::HUMAN :
            player1 = std::make_shared<bgf::Player<char>>(player1_name, 'X', bgf::PlayerType::HUMAN) ;
            break ;

        case bgf::PlayerType::RANDOM :
            player1 = std::make_shared<bgf::RandomPlayer<char>>(player1_name, 'X') ;
            break ;

        case bgf::PlayerType::AI :
            player1 = std::make_shared<Misere_Tic_Tac_Toe_AI>(player1_name, 'X') ;
            break ;
    }

    std::string player2_name = prompt_player_name("Player 2 (O): ") ;
    bgf::PlayerType player2_type = prompt_player_type("Player 2 (O): ") ;
    std::shared_ptr<bgf::Player<char>> player2 ;
    switch(player2_type){
        case bgf::PlayerType::HUMAN :
            player2 = std::make_shared<bgf::Player<char>>(player2_name, 'O', bgf::PlayerType::HUMAN) ;
            break ;

        case bgf::PlayerType::RANDOM :
            player2 = std::make_shared<bgf::RandomPlayer<char>>(player2_name, 'O') ;
            break ;

        case bgf::PlayerType::AI :
            player2 = std::make_shared<Misere_Tic_Tac_Toe_AI>(player2_name, 'O') ;
            break ;
    }

    return {player1, player2} ;
}

std::optional<bgf::Move<char>> Misere_Tic_Tac_Toe_ConsoleUI::get_human_move(const bgf::Player<char>& player){
    int x, y ;

    std::cout << player.get_name() << " enter row and column: " ;

    while (!(std::cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        std::cin.clear() ;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n') ;
        std::cout << "Invalid input. Please enter two numbers between 0 and 2: " ;
    }

    return bgf::Move<char>(x, y, player.get_symbol()) ;
}