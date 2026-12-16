#include "DiamondTicTacToe.h"
#include <algorithm>
#include <cstdlib>

using namespace bgf;

DiamondBoard::DiamondBoard() : Board<char>(7, 7, ' ') {
    for (int r = 0; r < 7; r++)
        for (int c = 0; c < 7; c++)
            if (std::abs(r - 3) + std::abs(c - 3) <= 3) board[r][c] = '.';
}

bool DiamondBoard::update_board(const Move<char>& m) {
    int r = m.get_x(), c = m.get_y();
    if (!in_bounds(r, c) || board[r][c] != '.') return false;
    board[r][c] = m.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const Move<char>& m) {
    board[m.get_x()][m.get_y()] = '.';
    n_moves--;
    return true;
}

bool DiamondBoard::has_won(char s) const {
    const int dr[4] = { 0, 1, 1, 1 }, dc[4] = { 1, 0, 1, -1 };
    bool three[4] = {}, four[4] = {};
    for (int r = 0; r < 7; r++)
        for (int c = 0; c < 7; c++)
            for (int d = 0; d < 4; d++) {
                int n = 0;
                while (n < 4 && in_bounds(r + n * dr[d], c + n * dc[d])
                       && board[r + n * dr[d]][c + n * dc[d]] == s) n++;
                if (n >= 3) three[d] = true;
                if (n == 4) four[d] = true;
            }
    for (int a = 0; a < 4; a++)
        for (int b = 0; b < 4; b++)
            if (a != b && three[a] && four[b]) return true;
    return false;
}

bool DiamondBoard::is_win(const Player<char>& p) const { return has_won(p.get_symbol()); }

bool DiamondBoard::is_draw(const Player<char>& p) const { return n_moves == 25 && !is_win(p); }

std::vector<Move<char>> DiamondBoard::get_valid_moves(char s) const {
    std::vector<Move<char>> moves;
    for (int d = 0; d <= 3; d++)  // center first
        for (int r = 0; r < 7; r++)
            for (int c = 0; c < 7; c++)
                if (std::abs(r - 3) + std::abs(c - 3) == d && board[r][c] == '.')
                    moves.emplace_back(r, c, s);
    return moves;
}

SmartPlayer::SmartPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

int SmartPlayer::search(DiamondBoard& b, char s, int depth, int alpha, int beta) {
    char enemy = s == 'X' ? 'O' : 'X';
    if (b.has_won(enemy)) return -(depth + 1);
    if (depth == 0 || b.get_n_moves() == 25) return 0;

    for (const auto& m : b.get_valid_moves(s)) {
        b.update_board(m);
        alpha = std::max(alpha, -search(b, enemy, depth - 1, -beta, -alpha));
        b.undo_move(m);
        if (alpha >= beta) break;
    }
    return alpha;
}

std::optional<Move<char>> SmartPlayer::choose_move() {
    DiamondBoard b = *static_cast<const DiamondBoard*>(boardPtr);
    char enemy = symbol == 'X' ? 'O' : 'X';
    int bestValue = -1000;
    std::optional<Move<char>> best;

    for (const auto& m : b.get_valid_moves(symbol)) {
        b.update_board(m);
        int value = -search(b, enemy, 3, -1000, -bestValue);
        b.undo_move(m);
        if (value > bestValue) {
            bestValue = value;
            best = m;
        }
    }
    return best;
}

std::array<std::shared_ptr<Player<char>>, 2> DiamondUI::setup_players() {
    auto create = [this](const std::string& label, char symbol) -> std::shared_ptr<Player<char>> {
        std::string name = prompt_player_name(label);
        PlayerType type = prompt_player_type(label);
        if (type == PlayerType::RANDOM) return std::make_shared<RandomPlayer<char>>(name, symbol);
        if (type == PlayerType::AI) return std::make_shared<SmartPlayer>(name, symbol);
        return std::make_shared<Player<char>>(name, symbol, type);
    };
    return { create("Player X", 'X'), create("Player O", 'O') };
}

std::optional<Move<char>> DiamondUI::get_human_move(const Player<char>& p) {
    std::cout << p.get_name() << " (" << p.get_symbol() << "), enter row and column: ";
    int r, c;
    if (std::cin >> r >> c) return Move<char>(r, c, p.get_symbol());
    if (std::cin.eof()) std::exit(0);
    std::cin.clear();
    std::cin.ignore(1000, '\n');
    return std::nullopt;
}

int main() {
    auto ui = std::make_shared<DiamondUI>();
    GameEngine<char> game(std::make_shared<DiamondBoard>(), ui->setup_players(), ui);
    game.run();
}
