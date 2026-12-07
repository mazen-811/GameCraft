#pragma once

#include "BoardGame_Framework.h"
#include <deque>

class InfinityBoard : public bgf::Board<char> {
private:
    static constexpr int MAX_ON_BOARD = 6;      
    std::deque<std::pair<int, int>> history;     
    char winner = ' ';

    bool has_line(char s) const;

public:
    InfinityBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    char get_winner() const;

    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    std::unique_ptr<bgf::Board<char>> clone() const override;
};

class InfinityAIPlayer : public bgf::Player<char> {
private:
    static constexpr int DEPTH = 5;

    static int minimax(const InfinityBoard& b, char turn, char me, int depth);

public:
    InfinityAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};

class InfinityUI : public bgf::ConsoleUI<char> {
private:
    std::shared_ptr<bgf::Player<char>> make_player(const std::string& label, char symbol);

public:
    InfinityUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
