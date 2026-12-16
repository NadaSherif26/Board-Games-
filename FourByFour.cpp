#include"FourByFour.h"
#include <cmath>
#include <iostream>
#include <limits>
#include <algorithm>

FourByFourBoard::FourByFourBoard() :bgf::Board<char>(4, 4, BLANK)
{
    board[0][0] = 'O';
    board[0][1] = 'X';
    board[0][2] = 'O';
    board[0][3] = 'X';
    board[3][0] = 'X';
    board[3][1] = 'O';
    board[3][2] = 'X';
    board[3][3] = 'O';
}

bool FourByFourBoard::update_board(const bgf::Move<char>& move)
{
    if (!move.has_origin())
    {
        return false;
    }
    auto origin = move.get_origin();

    int from_x = origin->first;
    int from_y = origin->second;

    int to_x = move.get_x();
    int to_y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y))
    {
        return false;
    }
    if (board[from_x][from_y] != symbol || board[to_x][to_y] != BLANK)
    {
        return false;
    }
 

    int row_difference = std::abs(to_x - from_x);
    int col_difference = std::abs(to_y - from_y);

    if (row_difference + col_difference != 1)
    {
        return false;
    }

    board[from_x][from_y] = BLANK;
    board[to_x][to_y] = symbol;

    ++n_moves;

    return true;

}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move)
{
    if (!move.has_origin())
    {
        return false;
    }
    auto origin = move.get_origin();

    int from_x = origin->first;
    int from_y = origin->second;

    int to_x = move.get_x();
    int to_y = move.get_y();
    char symbol = move.get_symbol();

    if (!in_bounds(from_x, from_y) || !in_bounds(to_x, to_y))
    {
        return false;
    }
    if (board[to_x][to_y] != symbol || board[from_x][from_y] != BLANK)
    {
        return false;
    }
    board[to_x][to_y] = BLANK;
    board[from_x][from_y] = symbol;

    --n_moves;
    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    for (int row = 0;row < 4;row++)
    {
        for (int col = 0;col < 4;col++)
        {
            if (board[row][col] != symbol)
            {
                continue;
            }

            if (col + 2 < 4 && board[row][col + 1] == symbol && board[row][col + 2] == symbol)
            {
                return true;
            }

            if (row + 2 < 4 && board[row+1][col] == symbol && board[row+2][col] == symbol)
            {
                return true;
            }

            if (col + 2 < 4 && row + 2 < 4 && board[row + 1][col + 1] == symbol && board[row+2][col + 2] == symbol)
            {
                return true;
            }

            if (col - 2 >= 0 && row + 2 < 4 && board[row + 1][col - 1] == symbol && board[row + 2][col - 2] == symbol)
            {
                return true;
            }
        }
    }
  
    return false;
}

bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const
{
    char next_symbol = (player.get_symbol() == 'X') ? 'O' : 'X';

    return get_valid_moves(next_symbol).empty();
}

std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const
{
    return std::make_unique<FourByFourBoard>(*this);
}

std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    int directions[4][2] = { {0, 1},{0, -1},{1, 0},{-1, 0} };

    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            if (board[row][col] != symbol)
                continue;

            for (int d = 0; d < 4; ++d)
            {
                int new_row = row + directions[d][0];
                int new_col = col + directions[d][1];

                if (in_bounds(new_row, new_col) &&
                    board[new_row][new_col] == BLANK)
                {
                    moves.emplace_back(new_row,new_col,symbol,row,col);
                }
            }
        }
    }

    return moves;
}

FourByFourSmartPlayer::FourByFourSmartPlayer(std::string name,char symbol) : bgf::Player<char>(name,symbol,bgf::PlayerType::AI)
{
}
char FourByFourSmartPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}
int FourByFourSmartPlayer::evaluate_board(const bgf::Board<char>& current_board) const
{
    const auto& matrix = current_board.get_board_matrix();

    int score = 0;

    int directions[4][2] =
    {
        {0, 1},
        {1, 0},
        {1, 1},
        {1, -1}
    };

    for (int row = 0; row < 4; ++row)
    {
        for (int col = 0; col < 4; ++col)
        {
            for (int d = 0; d < 4; ++d)
            {
                int row2 = row + directions[d][0];
                int col2 = col + directions[d][1];

                int row3 = row + 2 * directions[d][0];
                int col3 = col + 2 * directions[d][1];

                if (row3 < 0 || row3 >= 4 ||col3 < 0 || col3 >= 4)
                    continue;

                char cells[3] =
                {
                    matrix[row][col],
                    matrix[row2][col2],
                    matrix[row3][col3]
                };

                int mine = 0;
                int opponent = 0;

                for (char cell : cells)
                {
                    if (cell == symbol)
                        ++mine;

                    else if (cell == opponent_symbol())
                        ++opponent;
                }

                if (opponent == 0)
                {
                    if (mine == 2)
                        score += 10;

                    else if (mine == 1)
                        score += 2;
                }

                if (mine == 0)
                {
                    if (opponent == 2)
                        score -= 10;

                    else if (opponent == 1)
                        score -= 2;
                }
            }
        }
    }

    return score;
}

int FourByFourSmartPlayer::minimax(bgf::Board<char>& sim_board,int depth,bool maximizing) const
{
    bgf::Player<char> self( "AI", symbol, bgf::PlayerType::AI);

    bgf::Player<char> opponent("Opponent",opponent_symbol(),bgf::PlayerType::HUMAN );

    if (sim_board.is_win(self))
        return 100 - depth;

    if (sim_board.is_win(opponent))
        return depth - 100;

    char next_symbol =maximizing ? symbol : opponent_symbol();

    auto moves = sim_board.get_valid_moves(next_symbol);

    if (moves.empty())
        return 0;

    if (depth == 3)
        return evaluate_board(sim_board);

    if (maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves)
        {
            sim_board.update_board(move);

            int score = minimax(sim_board,depth + 1,false);

            sim_board.undo_move(move);

            best_score = std::max(best_score, score);
        }

        return best_score;
    }
    else
    {
        int best_score = std::numeric_limits<int>::max();

        for (const auto& move : moves)
        {
            sim_board.update_board(move);

            int score = minimax(sim_board,depth + 1,true);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}


std::optional<bgf::Move<char>>
FourByFourSmartPlayer::choose_move()
{
    const bgf::Board<char>* original_board = get_board_ptr();

    if (!original_board)
        return std::nullopt;

    auto sim_board = original_board->clone();

    if (!sim_board)
        return std::nullopt;

    auto moves = sim_board->get_valid_moves(symbol);

    if (moves.empty())
        return std::nullopt;

    int best_score = std::numeric_limits<int>::min();

    std::optional<bgf::Move<char>> best_move;

    for (const auto& move : moves)
    {
        sim_board->update_board(move);

        int score = minimax(*sim_board,1,false);

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

FourByFourConsoleUI::FourByFourConsoleUI()
    : bgf::ConsoleUI<char>(4)
{
}



std::array<std::shared_ptr<bgf::Player<char>>, 2>
FourByFourConsoleUI::setup_players()
{
    auto create_player =[this](const std::string& label, char symbol)-> std::shared_ptr<bgf::Player<char>>
        {
            std::string name = prompt_player_name(label);

            bgf::PlayerType type = prompt_player_type(label);

            switch (type)
            {
            case bgf::PlayerType::RANDOM:

                return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);

            case bgf::PlayerType::AI:

                return std::make_shared<FourByFourSmartPlayer>(name, symbol);

            case bgf::PlayerType::HUMAN:

            default:

                return std::make_shared<bgf::Player<char>>(name,symbol,bgf::PlayerType::HUMAN);
            }
        };

    return
    {
        create_player("Player X", 'X'),
        create_player("Player O", 'O')
    };
}


std::optional<bgf::Move<char>>
FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int from_x, from_y;
    int to_x, to_y;

    auto read_coordinate = [](const std::string& message)
        {
            int value;

            std::cout << message;

            while (!(std::cin >> value) ||value < 0 || value > 3)
            {
                std::cin.clear();

                std::cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');

                std::cout<< "Invalid input! Enter a number from 0 to 3: ";
            }

            return value;
        };

    std::cout << "\n"<< player.get_name()<< " (" << player.get_symbol() << ")\n";

    from_x = read_coordinate("Enter source row (0-3): ");

    from_y = read_coordinate("Enter source column (0-3): ");

    to_x = read_coordinate("Enter destination row (0-3): ");

    to_y = read_coordinate("Enter destination column (0-3): ");

    return bgf::Move<char>(to_x,to_y,player.get_symbol(),from_x,from_y);
}
