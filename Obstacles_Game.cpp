#include "Obstacles_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
using namespace std;

ObstaclesBoard::ObstaclesBoard()
    : bgf::Board<char>(6, 6, BLANK) {
}

int ObstaclesBoard::count_empty() const {
    int empty = 0;
    for (const auto& row : board) {
        for (char cell : row) {
            if (cell == BLANK) ++empty;
        }
    }
    return empty;
}

void ObstaclesBoard::add_obstacles(int amount) {
    vector<pair<int, int>> empty_cells;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) empty_cells.emplace_back(i, j);
        }
    }

    shuffle(empty_cells.begin(), empty_cells.end(), rng);

    for (int k = 0; k < amount && k < (int)empty_cells.size(); ++k) {
        board[empty_cells[k].first][empty_cells[k].second] = OBSTACLE;
    }
}

bool ObstaclesBoard::has_four(char symbol) const {
    static const int directions[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (const auto& d : directions) {
                int k = 0;
                while (k < 4) {
                    int nr = r + k * d[0];
                    int nc = c + k * d[1];
                    if (!in_bounds(nr, nc) || board[nr][nc] != symbol) break;
                    ++k;
                }
                if (k == 4) return true;
            }
        }
    }
    return false;
}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (sym == BLANK || sym == OBSTACLE) return false;

    board[x][y] = sym;
    ++n_moves;

    if (n_moves % 2 == 0 && !has_four(sym)) {
        add_obstacles(2);
    }
    return true;
}

bool ObstaclesBoard::is_win(const bgf::Player<char>& player) const {
    return has_four(player.get_symbol());
}

bool ObstaclesBoard::is_draw(const bgf::Player<char>& player) const {
    return count_empty() == 0 && !is_win(player);
}

unique_ptr<bgf::Board<char>> ObstaclesBoard::clone() const {
    return make_unique<ObstaclesBoard>(*this);
}

vector<bgf::Move<char>> ObstaclesBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;
    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < columns; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
ObstaclesAIPlayer::ObstaclesAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI) {
}

int ObstaclesAIPlayer::evaluate(bgf::Board<char>* board) {
    bgf::Player<char> me("AI", this->get_symbol(), bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", this->get_symbol() == 'X' ? 'O' : 'X', bgf::PlayerType::HUMAN);

    if (board->is_win(me)) return 100;
    if (board->is_win(opponent)) return -100;

    return 0;
}

int ObstaclesAIPlayer::minimax(bgf::Board<char>* board, int depth, int alpha, int beta, bool maximizing) {
    int score = evaluate(board);

    if (score == 100 || score == -100 || depth == 0 || board->get_valid_moves('X').empty() && board->get_valid_moves('O').empty())
        return score;

    char symbol = maximizing ? this->get_symbol() : (this->get_symbol() == 'X' ? 'O' : 'X');
    auto moves = board->get_valid_moves(symbol);

    if (maximizing) {
        int best = -1000;

        for (const auto& move : moves) {
            auto child = board->clone();
            child->update_board(move);

            best = max(best, minimax(child.get(), depth - 1, alpha, beta, false));
            alpha = max(alpha, best);

            if (beta <= alpha) break;
        }

        return best;
    }
    else {
        int best = 1000;

        for (const auto& move : moves) {
            auto child = board->clone();
            child->update_board(move);

            best = min(best, minimax(child.get(), depth - 1, alpha, beta, true));
            beta = min(beta, best);

            if (beta <= alpha) break;
        }

        return best;
    }
}

optional<bgf::Move<char>> ObstaclesAIPlayer::choose_move() {
    auto moves = this->get_board_ptr()->get_valid_moves(this->get_symbol());

    if (moves.empty()) return nullopt;

    int best_score = -1000;
    optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {
        auto child = this->get_board_ptr()->clone();
        child->update_board(move);

        int score = minimax(child.get(), 2, -1000, 1000, false);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}
ObstaclesConsoleUI::ObstaclesConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType ObstaclesConsoleUI::prompt_type_no_ai(const string& label) {
    cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n> ";
    int choice = 0;
    while (!(cin >> choice) || choice < 1 || choice > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }
    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

array<shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_type_no_ai(label);

        if (type == bgf::PlayerType::RANDOM)
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 5): ";

    while (!(cin >> x >> y) || x < 0 || x > 5 || y < 0 || y > 5) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 5: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
