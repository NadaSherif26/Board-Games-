#include "Memory_Board.h"

Memory_Board::Memory_Board():bgf::Board<char>(3, 3, BLANK){

}

bool Memory_Board::update_board(const bgf::Move<char>& move){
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

bool Memory_Board::is_win(const bgf::Player<char>& player) const{
    char c = player.get_symbol() ;

    if (((board[0][0] == c) && (board[1][1] == c) && (board[2][2] == c)) || ((board[0][2] == c) && (board[1][1] == c) && (board[2][0] == c))){
        return true ;
    }

    for(int i = 0; i < 3; i++){
        if ((board[i][0] == c) && (board[i][1] == c) && (board[i][2] == c)){
            return true ;
        }
    }

    for(int i = 0; i < 3; i++){
        if ((board[0][i] == c) && (board[1][i] == c) && (board[2][i] == c)){
            return true ;
        }
    }

    return false ;
}

bool Memory_Board::is_draw(const bgf::Player<char>& player) const{
    return (n_moves == 9 && !is_win(player)) ;
}

std::vector<bgf::Move<char>> Memory_Board::get_valid_moves(char symbol) const{
    std::vector<bgf::Move<char>> moves ;

    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if (board[i][j] == BLANK){
                moves.emplace_back(i, j, symbol) ;
            }
        }
    }
    return moves ;
}

std::vector<std::vector<char>> Memory_Board::get_display_matrix() const{
    std::vector<std::vector<char>> display_board = board ;

    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if (display_board[i][j] != BLANK){
                display_board[i][j] = HIDDEN_MARK ;
            }
        }
    }
    return display_board ;
}
