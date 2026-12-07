#include "InfinityTicTacToe.h"

#include <algorithm>


InfinityBoard::InfinityBoard() : Board<char>(3, 3, ' ') {}

bool InfinityBoard::has_line(char s) const {
    for (int i = 0; i < 3; ++i) {
        if (board[i][0] == s && board[i][1] == s && board[i][2] == s) return true;
        if (board[0][i] == s && board[1][i] == s && board[2][i] == s) return true;
    }
    if (board[0][0] == s && board[1][1] == s && board[2][2] == s) return true;
    if (board[0][2] == s && board[1][1] == s && board[2][0] == s) return true;
    return false;
}

bool InfinityBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x(), y = move.get_y();
    char s = move.get_symbol();

    if (s != 'X' && s != 'O') return false;
    if (!in_bounds(x, y) || board[x][y] != ' ') return false;

    board[x][y] = s;
    history.push_back({ x, y });
    ++n_moves;

    if (has_line(s)) {
        winner = s;
        return true;
    }

    if (static_cast<int>(history.size()) > MAX_ON_BOARD) {
        auto [ox, oy] = history.front();
        history.pop_front();
        board[ox][oy] = ' ';
    }
    return true;
}

bool InfinityBoard::is_win(const bgf::Player<char>& player) const {
    return winner == player.get_symbol();
}

bool InfinityBoard::is_draw(const bgf::Player<char>&) const {
    return false;   
}

char InfinityBoard::get_winner() const {
    return winner;
}

std::vector<bgf::Move<char>> InfinityBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    for (int i = 0; i < 3; ++i)
        for (int j = 0; j < 3; ++j)
            if (board[i][j] == ' ')
                moves.emplace_back(i, j, symbol);
    return moves;
}

std::unique_ptr<bgf::Board<char>> InfinityBoard::clone() const {
    return std::make_unique<InfinityBoard>(*this);
}


InfinityAIPlayer::InfinityAIPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, bgf::PlayerType::AI) {}

int InfinityAIPlayer::minimax(const InfinityBoard& b, char turn, char me, int depth) {
    char opp = (me == 'X') ? 'O' : 'X';
    if (b.get_winner() == me)  return 10 + depth;
    if (b.get_winner() == opp) return -(10 + depth);
    if (depth == 0) return 0;

    bool maximizing = (turn == me);
    int best = maximizing ? -1000 : 1000;
    char next = (turn == 'X') ? 'O' : 'X';

    for (const auto& m : b.get_valid_moves(turn)) {
        InfinityBoard copy(b);
        copy.update_board(m);
        int score = minimax(copy, next, me, depth - 1);
        best = maximizing ? std::max(best, score) : std::min(best, score);
    }
    return best;
}

std::optional<bgf::Move<char>> InfinityAIPlayer::choose_move() {
    auto* b = dynamic_cast<const InfinityBoard*>(get_board_ptr());
    if (!b) return std::nullopt;

    char opp = (symbol == 'X') ? 'O' : 'X';
    std::optional<bgf::Move<char>> best_move;
    int best_score = -1000;

    for (const auto& m : b->get_valid_moves(symbol)) {
        InfinityBoard copy(*b);
        copy.update_board(m);
        int score = minimax(copy, opp, symbol, DEPTH - 1);
        if (score > best_score) {
            best_score = score;
            best_move = m;
        }
    }
    return best_move;
}


InfinityUI::InfinityUI() : ConsoleUI<char>(3) {}

std::shared_ptr<bgf::Player<char>> InfinityUI::make_player(const std::string& label, char symbol) {
    std::string name = prompt_player_name(label);
    bgf::PlayerType type = prompt_player_type(label);
    switch (type) {
    case bgf::PlayerType::RANDOM:
        return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
    case bgf::PlayerType::AI:
        return std::make_shared<InfinityAIPlayer>(name, symbol);
    default:
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    }
}

std::array<std::shared_ptr<bgf::Player<char>>, 2> InfinityUI::setup_players() {
    return { make_player("Player 1 (X)", 'X'), make_player("Player 2 (O)", 'O') };
}

std::optional<bgf::Move<char>> InfinityUI::get_human_move(const bgf::Player<char>& player) {
    int r, c;
    std::cout << player.get_name() << " (" << player.get_symbol()
              << ") enter row and column (0-2): ";
    if (!(std::cin >> r >> c)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return std::nullopt;
    }
    return bgf::Move<char>(r, c, player.get_symbol());
}
