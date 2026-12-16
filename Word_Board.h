#pragma once

#include "BoardGame_Framework.h"
#include <memory>
#include <string>
#include <unordered_set>
#include <vector>

class Word_Board : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    std::unordered_set<std::string> dictionary;

    void load_dictionary(const std::string& filename);
    static std::string to_upper(std::string s);

public:
    explicit Word_Board(const std::string& dict_file = "dic.txt");

    bool is_valid_word(const std::string& word) const;
    bool has_any_valid_word() const;

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
