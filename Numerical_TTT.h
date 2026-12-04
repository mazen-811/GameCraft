#pragma once
#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;
    std::array<bool, 10> used{};
    std::vector<int> history;

    bool line_sums_to_15(int a, int b, int c) const;

public:
    static constexpr int ODD_PLAYER = 1;
    static constexpr int EVEN_PLAYER = 2;

    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;

    bool is_number_used(int n) const { return n >= 1 && n <= 9 && used[n]; }
};

class NumericalMinimaxPlayer : public bgf::Player<int> {
private:
    std::mt19937 rng{ std::random_device{}() };

    int opponent_symbol() const;
    int minimax(bgf::Board<int>& sim, int depth, int limit, bool maximizing, int alpha, int beta) const;

public:
    NumericalMinimaxPlayer(std::string name, int symbol);
    std::optional<bgf::Move<int>> choose_move() override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    void display_board_matrix(const std::vector<std::vector<int>>& matrix) const override;
    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
