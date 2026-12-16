#include "Diamond_Tic_Tac_Toe.h"
#include <iostream>
#include <algorithm>
#include <limits>
#include <cstdlib>
#include <string>

// Diamond_Tic_Tac_Toe_Board

Diamond_Tic_Tac_Toe_Board::Diamond_Tic_Tac_Toe_Board() : bgf::Board<char>(5, 5, BLANK){

}

bool Diamond_Tic_Tac_Toe_Board::update_board(const bgf::Move<char>& move) {

    int x = move.get_x() ;
    int y = move.get_y() ;

    if (in_bounds(x, y) && get_cell(x, y) == BLANK) {

        board[x][y] = move.get_symbol() ;
        n_moves++ ;

        return true ;
    }

    return false ;
}


bool Diamond_Tic_Tac_Toe_Board::is_win(const bgf::Player<char>& player) const {

    char c = player.get_symbol() ;

    int dx[4] = {0, 1, 1, 1} ;
    int dy[4] = {1, 0, 1, -1} ;

    bool has3[4] = {false, false, false, false} ;
    bool has4[4] = {false, false, false, false} ;

    for (int d = 0; d < 4; d++) {

        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {

                int len = 0 ;

                while (in_bounds(i + len * dx[d], j + len * dy[d]) &&
                       board[i + len * dx[d]][j + len * dy[d]] == c) {

                    len++ ;
                }

                if (len == 3) {
                    has3[d] = true ;
                }

                if (len == 4) {
                    has4[d] = true ;
                }
            }
        }
    }

    for (int d1 = 0; d1 < 4; d1++) {
        for (int d2 = 0; d2 < 4; d2++) {

            if (d1 != d2 && has3[d1] && has4[d2]) {
                return true ;
            }
        }
    }

    return false ;
}


bool Diamond_Tic_Tac_Toe_Board::is_draw(const bgf::Player<char>& player) const {

    return (n_moves == 25) ;
}


std::vector<bgf::Move<char>>
Diamond_Tic_Tac_Toe_Board::get_valid_moves(char symbol) const {

    std::vector<bgf::Move<char>> moves ;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol) ;
            }
        }
    }

    return moves ;
}


// Diamond_Tic_Tac_Toe_AI

Diamond_Tic_Tac_Toe_AI::Diamond_Tic_Tac_Toe_AI(
    std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {

}


std::optional<bgf::Move<char>>
Diamond_Tic_Tac_Toe_AI::choose_move() {

    const bgf::Board<char>* game_board = this->get_board_ptr() ;

    if (game_board == nullptr) {
        return std::nullopt ;
    }

    auto moves = game_board->get_valid_moves(this->get_symbol()) ;
    auto matrix = game_board->get_board_matrix() ;

    if (moves.empty()) {
        return std::nullopt ;
    }

    char ai_symbol = this->get_symbol() ;
    char opponent_symbol = (ai_symbol == 'X') ? 'O' : 'X' ;

    int best_score = -1000 ;
    std::optional<bgf::Move<char>> best_move ;

    int max_depth = 3 ;

    for (const auto& move : moves) {

        int x = move.get_x() ;
        int y = move.get_y() ;

        matrix[x][y] = ai_symbol ;

        int score = minimax(matrix, moves, opponent_symbol, 1, max_depth) ;

        matrix[x][y] = ' ' ;

        if (score > best_score) {
            best_score = score ;
            best_move = move ;
        }
    }

    return best_move ;
}


int Diamond_Tic_Tac_Toe_AI::minimax(
    std::vector<std::vector<char>>& board,
    const std::vector<bgf::Move<char>>& moves,
    char current_symbol, int depth, int max_depth) {

    char ai_symbol = this->get_symbol() ;
    char opponent_symbol = (ai_symbol == 'X') ? 'O' : 'X' ;

    bool ai_win = false ;
    bool opponent_win = false ;

    int dx[4] = {0, 1, 1, 1} ;
    int dy[4] = {1, 0, 1, -1} ;

    bool ai3[4] = {false, false, false, false} ;
    bool ai4[4] = {false, false, false, false} ;
    bool op3[4] = {false, false, false, false} ;
    bool op4[4] = {false, false, false, false} ;

    for (int d = 0; d < 4; d++) {
        for (int i = 0; i < 5; i++) {
            for (int j = 0; j < 5; j++) {

                int ai_len = 0 ;
                int op_len = 0 ;

                while (i + ai_len * dx[d] >= 0 &&
                       i + ai_len * dx[d] < 5 &&
                       j + ai_len * dy[d] >= 0 &&
                       j + ai_len * dy[d] < 5 &&
                       board[i + ai_len * dx[d]][j + ai_len * dy[d]] == ai_symbol) {
                    ai_len++ ;
                }

                while (i + op_len * dx[d] >= 0 &&
                       i + op_len * dx[d] < 5 &&
                       j + op_len * dy[d] >= 0 &&
                       j + op_len * dy[d] < 5 &&
                       board[i + op_len * dx[d]][j + op_len * dy[d]] == opponent_symbol) {
                    op_len++ ;
                }

                if (ai_len == 3) ai3[d] = true ;
                if (ai_len == 4) ai4[d] = true ;

                if (op_len == 3) op3[d] = true ;
                if (op_len == 4) op4[d] = true ;
            }
        }
    }

    for (int d1 = 0; d1 < 4; d1++) {
        for (int d2 = 0; d2 < 4; d2++) {

            if (d1 != d2 && ai3[d1] && ai4[d2]) {
                ai_win = true ;
            }

            if (d1 != d2 && op3[d1] && op4[d2]) {
                opponent_win = true ;
            }
        }
    }

    if (ai_win) {
        return 100 - depth ;
    }

    if (opponent_win) {
        return -100 + depth ;
    }

    if (depth == max_depth) {
        return evaluate_board(board) ;
    }

    bool empty_found = false ;

    for (const auto& move : moves) {
        int x = move.get_x() ;
        int y = move.get_y() ;

        if (board[x][y] == ' ') {
            empty_found = true ;
            break ;
        }
    }

    if (!empty_found) {
        return 0 ;
    }

    if (current_symbol == ai_symbol) {

        int best_score = -1000 ;

        for (const auto& move : moves) {

            int x = move.get_x() ;
            int y = move.get_y() ;

            if (board[x][y] == ' ') {

                board[x][y] = current_symbol ;

                int score = minimax(board, moves, opponent_symbol, depth + 1, max_depth) ;

                board[x][y] = ' ' ;

                best_score = std::max(best_score, score) ;
            }
        }

        return best_score ;
    }

    else {

        int best_score = 1000 ;

        for (const auto& move : moves) {

            int x = move.get_x() ;
            int y = move.get_y() ;

            if (board[x][y] == ' ') {

                board[x][y] = current_symbol ;

                int score = minimax(board, moves, ai_symbol, depth + 1, max_depth) ;

                board[x][y] = ' ' ;

                best_score = std::min(best_score, score) ;
            }
        }

        return best_score ;
    }
}


int Diamond_Tic_Tac_Toe_AI::evaluate_board(
    const std::vector<std::vector<char>>& board) {

    char ai_symbol = this->get_symbol() ;
    char opponent_symbol = (ai_symbol == 'X') ? 'O' : 'X' ;

    int score = 0 ;

    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {

            if (board[i][j] == ai_symbol) {
                score++ ;
            }
            else if (board[i][j] == opponent_symbol) {
                score-- ;
            }
        }
    }

    return score ;
}


// Diamond_Tic_Tac_Toe_ConsoleUI

std::array<std::shared_ptr<bgf::Player<char>>, 2>
Diamond_Tic_Tac_Toe_ConsoleUI::setup_players() {

    std::string player1_name = prompt_player_name("Player 1 (X)") ;
    bgf::PlayerType player1_type = prompt_player_type("Player 1 (X)") ;

    std::shared_ptr<bgf::Player<char>> player1 ;

    switch (player1_type) {

        case bgf::PlayerType::HUMAN:
            player1 = std::make_shared<bgf::Player<char>>(
                player1_name, 'X', bgf::PlayerType::HUMAN) ;
            break ;

        case bgf::PlayerType::RANDOM:
            player1 = std::make_shared<bgf::RandomPlayer<char>>(
                player1_name, 'X') ;
            break ;

        case bgf::PlayerType::AI:
            player1 = std::make_shared<Diamond_Tic_Tac_Toe_AI>(
                player1_name, 'X') ;
            break ;
    }

    std::string player2_name = prompt_player_name("Player 2 (O)") ;
    bgf::PlayerType player2_type = prompt_player_type("Player 2 (O)") ;

    std::shared_ptr<bgf::Player<char>> player2 ;

    switch (player2_type) {

        case bgf::PlayerType::HUMAN:
            player2 = std::make_shared<bgf::Player<char>>(
                player2_name, 'O', bgf::PlayerType::HUMAN) ;
            break ;

        case bgf::PlayerType::RANDOM:
            player2 = std::make_shared<bgf::RandomPlayer<char>>(
                player2_name, 'O') ;
            break ;

        case bgf::PlayerType::AI:
            player2 = std::make_shared<Diamond_Tic_Tac_Toe_AI>(
                player2_name, 'O') ;
            break ;
    }

    return {player1, player2} ;
}


std::optional<bgf::Move<char>>
Diamond_Tic_Tac_Toe_ConsoleUI::get_human_move(
    const bgf::Player<char>& player) {

    int x, y ;

    std::cout << player.get_name() << " enter row and column: " ;

    while (!(std::cin >> x >> y) ||
           x < 0 || x > 4 || y < 0 || y > 4) {

        std::cin.clear() ;
        std::cin.ignore(
            std::numeric_limits<std::streamsize>::max(), '\n') ;

        std::cout << "Invalid input. Please enter two numbers between 0 and 4: " ;
    }

    return bgf::Move<char>(x, y, player.get_symbol()) ;
}

void Diamond_Tic_Tac_Toe_ConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix) const {

    const int middle_line = DIAMOND_GRID_SIZE - 1 ;     
    const int last_line   = 2 * (DIAMOND_GRID_SIZE - 1) ; 

    std::cout << "\n" ;

    for (int line = 0; line <= last_line; line++) {

        int indentation = 3 * std::abs(middle_line - line) ;
        std::cout << std::string(indentation, ' ') ;

        int first_row = std::min(middle_line, line) ;
        int last_row  = std::max(0, line - middle_line) ;

        for (int row = first_row; row >= last_row; row--) {

            int col = line - row ;

            if (matrix[row][col] == DIAMOND_EMPTY_CELL) {
                std::cout << "[" << row << "," << col << "] " ;
            }
            else {
                std::cout << "[ " << matrix[row][col] << " ] " ;
            }
        }

        std::cout << "\n\n" ;
    }
}