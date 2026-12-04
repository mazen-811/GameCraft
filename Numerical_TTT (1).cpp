#include "Numerical_TTT.h"
#include <algorithm>
#include <iostream>
#include <limits>

NumericalBoard::NumericalBoard() : bgf::Board<int>(3, 3, BLANK) {}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int num = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (num < 1 || num > 9 || used[num]) return false;

    bool odd_turn = (n_moves % 2 == 0);
    if ((num % 2 == 1) != odd_turn) return false;

    board[x][y] = num;
    used[num] = true;
    history.push_back(num);
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;
    if (board[x][y] != move.get_symbol()) return false;

    used[board[x][y]] = false;
    board[x][y] = BLANK;
    history.pop_back();
    --n_moves;
    return true;
}

bool NumericalBoard::line_sums_to_15(int a, int b, int c) const {
    return a != BLANK && b != BLANK && c != BLANK && a + b + c == 15;
}

bool NumericalBoard::is_win(const bgf::Player<int>& player) const {
    if (history.empty()) return false;

    bool last_was_odd = (history.back() % 2 == 1);
    bool player_is_odd = (player.get_symbol() == ODD_PLAYER);
    if (last_was_odd != player_is_odd) return false;

    for (int i = 0; i < 3; ++i) {
        if (line_sums_to_15(board[i][0], board[i][1], board[i][2])) return true;
        if (line_sums_to_15(board[0][i], board[1][i], board[2][i])) return true;
    }
    return line_sums_to_15(board[0][0], board[1][1], board[2][2]) ||
        line_sums_to_15(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    int first = (symbol == ODD_PLAYER) ? 1 : 2;

    for (int num = first; num <= 9; num += 2) {
        if (used[num]) continue;
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < columns; ++j)
                if (board[i][j] == BLANK)
                    moves.emplace_back(i, j, num);
    }
    return moves;
}

NumericalMinimaxPlayer::NumericalMinimaxPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) {}

int NumericalMinimaxPlayer::opponent_symbol() const {
    return (symbol == NumericalBoard::ODD_PLAYER) ? NumericalBoard::EVEN_PLAYER
        : NumericalBoard::ODD_PLAYER;
}

int NumericalMinimaxPlayer::minimax(bgf::Board<int>& sim, int depth, int limit,
    bool maximizing, int alpha, int beta) const {
    bgf::Player<int> self_probe(name, symbol, bgf::PlayerType::AI);
    bgf::Player<int> opp_probe("Opponent", opponent_symbol(), bgf::PlayerType::HUMAN);

    if (sim.is_win(self_probe)) return 100 - depth;
    if (sim.is_win(opp_probe))  return depth - 100;
    if (sim.is_draw(self_probe)) return 0;
    if (depth >= limit) return 0;

    if (maximizing) {
        int best = std::numeric_limits<int>::min();
        for (const auto& mv : sim.get_valid_moves(symbol)) {
            sim.update_board(mv);
            best = std::max(best, minimax(sim, depth + 1, limit, false, alpha, beta));
            sim.undo_move(mv);
            alpha = std::max(alpha, best);
            if (beta <= alpha) break;
        }
        return best;
    }
    int best = std::numeric_limits<int>::max();
    for (const auto& mv : sim.get_valid_moves(opponent_symbol())) {
        sim.update_board(mv);
        best = std::min(best, minimax(sim, depth + 1, limit, true, alpha, beta));
        sim.undo_move(mv);
        beta = std::min(beta, best);
        if (beta <= alpha) break;
    }
    return best;
}

std::optional<bgf::Move<int>> NumericalMinimaxPlayer::choose_move() {
    const bgf::Board<int>* board = get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<int>> sim = board->clone();
    if (!sim) return std::nullopt;

    auto candidates = sim->get_valid_moves(symbol);
    if (candidates.empty()) return std::nullopt;

    int remaining = 9 - sim->get_n_moves();
    int limit = (remaining <= 7) ? remaining : 4;

    int best_score = std::numeric_limits<int>::min();
    std::vector<bgf::Move<int>> best_moves;

    for (const auto& mv : candidates) {
        sim->update_board(mv);
        int score = minimax(*sim, 1, limit, false,
            std::numeric_limits<int>::min(), std::numeric_limits<int>::max());
        sim->undo_move(mv);

        if (score > best_score) { best_score = score; best_moves.clear(); }
        if (score == best_score) best_moves.push_back(mv);
    }

    std::uniform_int_distribution<int> dist(0, static_cast<int>(best_moves.size()) - 1);
    return best_moves[dist(rng)];
}

NumericalConsoleUI::NumericalConsoleUI() : bgf::ConsoleUI<int>(3) {}

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    int rows = static_cast<int>(matrix.size());
    int cols = static_cast<int>(matrix[0].size());

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j) std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == 0) std::cout << std::setw(cell_width) << ' ' << " |";
            else                   std::cout << std::setw(cell_width) << matrix[i][j] << " |";
        }
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);

        switch (type) {
        case bgf::PlayerType::RANDOM:
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        case bgf::PlayerType::AI:
            return std::make_shared<NumericalMinimaxPlayer>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };

    return {
        create_player("Player 1 (odd numbers)",  NumericalBoard::ODD_PLAYER),
        create_player("Player 2 (even numbers)", NumericalBoard::EVEN_PLAYER)
    };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    bool odd = (player.get_symbol() == NumericalBoard::ODD_PLAYER);

    std::cout << "\n" << player.get_name() << ", your available numbers:";
    const bgf::Board<int>* b = player.get_board_ptr();
    for (int n = odd ? 1 : 2; n <= 9; n += 2) {
        bool taken = false;
        if (b) {
            for (const auto& row : b->get_board_matrix())
                for (int v : row) if (v == n) taken = true;
        }
        if (!taken) std::cout << ' ' << n;
    }
    std::cout << "\nEnter row, column and number (e.g. 1 2 5): ";

    int x, y, num;
    while (!(std::cin >> x >> y >> num) || x < 0 || x > 2 || y < 0 || y > 2 ||
        num < 1 || num > 9 || (num % 2 == 1) != odd) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Row/col in 0..2 and a number from your set ("
            << (odd ? "odd" : "even") << "): ";
    }
    return bgf::Move<int>(x, y, num);
}
