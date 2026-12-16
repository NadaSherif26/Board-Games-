
#include "Pyramid_XO.h"
#include<iostream>
using namespace std;
#include <limits>
#include <algorithm>

PyramidBoard::PyramidBoard()
    : bgf::Board<char>(3, 5, BLANK)
{
}

bool PyramidBoard::is_valid_cell(int row, int col) const
{
    if (row == 0 && col == 2)
        return true;

    if (row == 1 && col >= 1 && col <= 3)
        return true;

    if (row == 2 && col >= 0 && col <= 4)
        return true;

    return false;
}

bool PyramidBoard::update_board(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();

    char symbol = move.get_symbol();

    if (!is_valid_cell(row, col) || board[row][col] != BLANK)
        return false;

    board[row][col] = symbol;

    n_moves++;

    return true;
}


bool PyramidBoard::undo_move(const bgf::Move<char>& move)
{
    int row = move.get_x();
    int col = move.get_y();

    char symbol = move.get_symbol();

    if (!is_valid_cell(row, col) || board[row][col] != symbol)
        return false;

    board[row][col] = BLANK;

    n_moves--;

    return true;
}

bool PyramidBoard::is_win(const bgf::Player<char>& player) const
{
    char symbol = player.get_symbol();

    int lines[7][3][2] =
    {
        {{0,2}, {1,1}, {2,0}},
        {{0,2}, {1,2}, {2,2}},
        {{0,2}, {1,3}, {2,4}},
        {{1,1}, {1,2}, {1,3}},
        {{2,0}, {2,1}, {2,2}},
        {{2,1}, {2,2}, {2,3}},
        {{2,2}, {2,3}, {2,4}}
    };

    for (int i = 0; i < 7; i++)
    {
        int r1 = lines[i][0][0];
        int c1 = lines[i][0][1];

        int r2 = lines[i][1][0];
        int c2 = lines[i][1][1];

        int r3 = lines[i][2][0];
        int c3 = lines[i][2][1];

        if (board[r1][c1] == symbol &&
            board[r2][c2] == symbol &&
            board[r3][c3] == symbol)
        {
            return true;
        }
    }

    return false;
}

bool PyramidBoard::is_draw(const bgf::Player<char>& player) const
{
    return n_moves == 9 && !is_win(player);
}



std::unique_ptr<bgf::Board<char>> PyramidBoard::clone() const
{
    return std::make_unique<PyramidBoard>(*this);
}


std::vector<bgf::Move<char>>
PyramidBoard::get_valid_moves(char symbol) const
{
    std::vector<bgf::Move<char>> moves;

    for (int row = 0; row < 3; row++)
    {
        for (int col = 0; col < 5; col++)
        {
            if (is_valid_cell(row, col) && board[row][col] == BLANK)
            {
                moves.push_back(
                    bgf::Move<char>(row, col, symbol)
                );
            }
        }
    }

    return moves;
}


PyramidSmartPlayer::PyramidSmartPlayer(std::string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI)
{
}

char PyramidSmartPlayer::opponent_symbol() const
{
    return (symbol == 'X') ? 'O' : 'X';
}


int PyramidSmartPlayer::evaluate_board(
    const bgf::Board<char>& current_board) const
{
    const auto& matrix = current_board.get_board_matrix();

    int score = 0;

    int lines[7][3][2] =
    {
        {{1,1}, {1,2}, {1,3}},
        {{2,0}, {2,1}, {2,2}},
        {{2,1}, {2,2}, {2,3}},
        {{2,2}, {2,3}, {2,4}},
        {{0,2}, {1,2}, {2,2}},
        {{0,2}, {1,1}, {2,0}},
        {{0,2}, {1,3}, {2,4}}
    };

    for (int i = 0; i < 7; i++)
    {
        int mine = 0;
        int opponent = 0;

        for (int j = 0; j < 3; j++)
        {
            int row = lines[i][j][0];
            int col = lines[i][j][1];

            if (matrix[row][col] == symbol)
                mine++;

            else if (matrix[row][col] == opponent_symbol())
                opponent++;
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

    return score;
}

int PyramidSmartPlayer::minimax(
    bgf::Board<char>& sim_board,
    int depth,
    bool maximizing) const
{
    bgf::Player<char> self("AI", symbol, bgf::PlayerType::AI);

    bgf::Player<char> opponent(
        "Opponent",
        opponent_symbol(),
        bgf::PlayerType::HUMAN
    );

    if (sim_board.is_win(self))
        return 100 - depth;

    if (sim_board.is_win(opponent))
        return depth - 100;

    if (depth == 3)
        return evaluate_board(sim_board);

    char next_symbol = maximizing ? symbol : opponent_symbol();

    auto moves = sim_board.get_valid_moves(next_symbol);

    if (moves.empty())
        return 0;

    if (maximizing)
    {
        int best_score = std::numeric_limits<int>::min();

        for (const auto& move : moves)
        {
            sim_board.update_board(move);

            int score = minimax(sim_board, depth + 1, false);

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

            int score = minimax(sim_board, depth + 1, true);

            sim_board.undo_move(move);

            best_score = std::min(best_score, score);
        }

        return best_score;
    }
}

std::optional<bgf::Move<char>>
PyramidSmartPlayer::choose_move()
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

        int score = minimax(*sim_board, 1, false);

        sim_board->undo_move(move);

        if (score > best_score)
        {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

PyramidConsoleUI::PyramidConsoleUI()
    : bgf::ConsoleUI<char>(3)
{
}

void PyramidConsoleUI::display_board_matrix(
    const std::vector<std::vector<char>>& matrix
) const
{
    cout << "\n";

    
    cout << "        +---+\n";
    cout << "        | " << matrix[0][2] << " |\n";
    cout << "        +---+\n";

 
    cout << "    +---+---+---+\n";
    cout << "    | " << matrix[1][1]
        << " | " << matrix[1][2]
        << " | " << matrix[1][3] << " |\n";
    cout << "    +---+---+---+\n";

    cout << "+---+---+---+---+---+\n";
    cout << "| " << matrix[2][0]
        << " | " << matrix[2][1]
        << " | " << matrix[2][2]
        << " | " << matrix[2][3]
        << " | " << matrix[2][4] << " |\n";
    cout << "+---+---+---+---+---+\n";
}
std::array<std::shared_ptr<bgf::Player<char>>, 2>
PyramidConsoleUI::setup_players()
{
    std::array<std::shared_ptr<bgf::Player<char>>, 2> players;

    std::string name;
    bgf::PlayerType type;

    name = prompt_player_name("Player 1");
    type = prompt_player_type("Player 1");

    switch (type)
    {
    case bgf::PlayerType::HUMAN:
        players[0] = std::make_shared<bgf::Player<char>>(
            name, 'X', bgf::PlayerType::HUMAN
        );
        break;

    case bgf::PlayerType::RANDOM:
        players[0] = std::make_shared<bgf::RandomPlayer<char>>(
            name, 'X'
        );
        break;

    case bgf::PlayerType::AI:
        players[0] = std::make_shared<PyramidSmartPlayer>(
            name, 'X'
        );
        break;
    }

    name = prompt_player_name("Player 2");
    type = prompt_player_type("Player 2");

    switch (type)
    {
    case bgf::PlayerType::HUMAN:
        players[1] = std::make_shared<bgf::Player<char>>(name, 'O', bgf::PlayerType::HUMAN);
        break;

    case bgf::PlayerType::RANDOM:
        players[1] = std::make_shared<bgf::RandomPlayer<char>>(name, 'O');
        break;

    case bgf::PlayerType::AI:
        players[1] = std::make_shared<PyramidSmartPlayer>(name, 'O');
        break;
    }

    return players;
}
std::optional<bgf::Move<char>>
PyramidConsoleUI::get_human_move(const bgf::Player<char>& player)
{
    int row, col;

    cout << "\n" << player.get_name()
        << " (" << player.get_symbol() << ")\n";

    while (true)
    {
        cout << "Enter row (0-2): ";
        cin >> row;

        cout << "Enter column (0-4): ";
        cin >> col;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(),'\n');

            cout << "Invalid input. Try again.\n";
            continue;
        }

        if (row < 0 || row > 2 || col < 0 || col > 4)
        {
            cout << "Invalid position. Try again.\n";
            continue;
        }

        bool valid =
            (row == 0 && col == 2) ||
            (row == 1 && col >= 1 && col <= 3) ||
            (row == 2 && col >= 0 && col <= 4);

        if (!valid)
        {
            cout << "This position is outside the pyramid.\n";
            continue;
        }

        return bgf::Move<char>(row, col, player.get_symbol());
    }
}
