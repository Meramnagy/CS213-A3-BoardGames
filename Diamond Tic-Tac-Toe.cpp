#include "DiamondTicTacToe.h"

using namespace bgf;

DiamondBoard::DiamondBoard() : Board<char>(7, 7, ' ') {
    for (int r = 0; r < 7; r++)
        for (int c = 0; c < 7; c++)
            if (is_playable(r, c)) board[r][c] = '.';
}

bool DiamondBoard::is_playable(int r, int c) {
    return std::abs(r - 3) + std::abs(c - 3) <= 3;
}

bool DiamondBoard::update_board(const Move<char>& m) {
    int r = m.get_x(), c = m.get_y();
    if (!is_playable(r, c) || board[r][c] != '.') return false;
    board[r][c] = m.get_symbol();
    n_moves++;
    return true;
}

bool DiamondBoard::undo_move(const Move<char>& m) {
    board[m.get_x()][m.get_y()] = '.';
    n_moves--;
    return true;
}

void DiamondBoard::scan(char s, int best[2][4], int& total) const {
    const int dr[4] = { 0, 1, 1, 1 }, dc[4] = { 1, 0, 1, -1 };
    for (int d = 0; d < 4; d++)
        for (int r = 0; r < 7; r++)
            for (int c = 0; c < 7; c++)
                for (int len = 3; len <= 4; len++) {
                    int count = 0, k = 0;
                    for (; k < len; k++) {
                        int i = r + k * dr[d], j = c + k * dc[d];
                        if (!is_playable(i, j) || (board[i][j] != s && board[i][j] != '.')) break;
                        if (board[i][j] == s) count++;
                    }
                    if (k < len) continue;
                    best[len - 3][d] = std::max(best[len - 3][d], count);
                    total += count * count * count;
                }
}

bool DiamondBoard::has_won(char s) const {
    int best[2][4] = {}, total = 0;
    scan(s, best, total);
    for (int a = 0; a < 4; a++)
        for (int b = 0; b < 4; b++)
            if (a != b && best[1][a] == 4 && best[0][b] == 3) return true;
    return false;
}

int DiamondBoard::score(char s) const {
    int best[2][4] = {}, total = 0, combo = 0;
    scan(s, best, total);
    for (int a = 0; a < 4; a++)
        for (int b = 0; b < 4; b++)
            if (a != b && best[1][a] && best[0][b])
                combo = std::max(combo, best[1][a] + best[0][b]);
    return total + (8 << combo);
}

bool DiamondBoard::is_win(const Player<char>& p) const {
    return has_won(p.get_symbol());
}

bool DiamondBoard::is_draw(const Player<char>& p) const {
    return n_moves == 25 && !is_win(p);
}

std::vector<Move<char>> DiamondBoard::get_valid_moves(char s) const {
    std::vector<Move<char>> moves;
    for (int r = 0; r < 7; r++)
        for (int c = 0; c < 7; c++)
            if (board[r][c] == '.') moves.emplace_back(r, c, s);
    std::stable_sort(moves.begin(), moves.end(), [](const Move<char>& a, const Move<char>& b) {
        return std::abs(a.get_x() - 3) + std::abs(a.get_y() - 3)
             < std::abs(b.get_x() - 3) + std::abs(b.get_y() - 3);
    });
    return moves;
}

SmartPlayer::SmartPlayer(std::string name, char symbol)
    : Player<char>(name, symbol, PlayerType::AI) {}

int SmartPlayer::search(DiamondBoard& b, char s, int depth, int alpha, int beta) {
    char enemy = s == 'X' ? 'O' : 'X';
    if (b.get_n_moves() == 25) return 0;
    if (depth == 0) return b.score(s) - b.score(enemy);

    for (const auto& m : b.get_valid_moves(s)) {
        b.update_board(m);
        int value = b.has_won(s) ? 100000 + depth : -search(b, enemy, depth - 1, -beta, -alpha);
        b.undo_move(m);
        alpha = std::max(alpha, value);
        if (alpha >= beta) break;
    }
    return alpha;
}

std::optional<Move<char>> SmartPlayer::choose_move() {
    DiamondBoard b = *static_cast<const DiamondBoard*>(boardPtr);
    char enemy = symbol == 'X' ? 'O' : 'X';
    int depth = b.get_n_moves() < 13 ? 4 : 6;
    int alpha = -1000000;
    std::optional<Move<char>> best;

    for (const auto& m : b.get_valid_moves(symbol)) {
        b.update_board(m);
        int value = b.has_won(symbol) ? 200000 : -search(b, enemy, depth - 1, -1000000, -alpha);
        b.undo_move(m);
        if (value > alpha) {
            alpha = value;
            best = m;
        }
    }
    return best;
}

std::array<std::shared_ptr<Player<char>>, 2> DiamondUI::setup_players() {
    return { std::make_shared<Player<char>>("You", 'X', PlayerType::HUMAN),
             std::make_shared<SmartPlayer>("Computer", 'O') };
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
    bgf::GameEngine<char> game(std::make_shared<DiamondBoard>(), ui->setup_players(), ui);
    game.run();
}
