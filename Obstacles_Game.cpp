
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
            if (board[i][j] == BLANK)
                empty_cells.emplace_back(i, j);
        }
    }

    shuffle(empty_cells.begin(), empty_cells.end(), rng);

    for (int k = 0; k < amount && k < (int)empty_cells.size(); ++k) {
        board[empty_cells[k].first][empty_cells[k].second] = OBSTACLE;
    }
}

bool ObstaclesBoard::has_four(char symbol) const {
    static const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (const auto& d : directions) {
                int k = 0;

                while (k < 4) {
                    int nr = r + k * d[0];
                    int nc = c + k * d[1];

                    if (!in_bounds(nr, nc) || board[nr][nc] != symbol)
                        break;

                    ++k;
                }

                if (k == 4)
                    return true;
            }
        }
    }

    return false;
}

bool ObstaclesBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    if (sym == BLANK || sym == OBSTACLE)
        return false;

    board[x][y] = sym;
    ++n_moves;

    if (n_moves % 2 == 0 && !has_four(sym))
        add_obstacles(2);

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
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }

    return moves;
}

ObstaclesAIPlayer::ObstaclesAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent_symbol(symbol == 'X' ? 'O' : 'X') {
}

int ObstaclesAIPlayer::evaluate(const bgf::Board<char>& current_board) const {
    bgf::Player<char> ai_player("AI", this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);

    if (current_board.is_win(ai_player))
        return 100000;

    if (current_board.is_win(opponent))
        return -100000;

    const auto& matrix = current_board.get_board_matrix();

    static const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    int score = 0;

    for (int r = 0; r < current_board.get_rows(); ++r) {
        for (int c = 0; c < current_board.get_columns(); ++c) {
            for (const auto& d : directions) {
                int ai_count = 0;
                int opponent_count = 0;
                bool blocked = false;

                for (int k = 0; k < 4; ++k) {
                    int nr = r + k * d[0];
                    int nc = c + k * d[1];

                    if (nr < 0 || nr >= current_board.get_rows() ||
                        nc < 0 || nc >= current_board.get_columns()) {
                        blocked = true;
                        break;
                    }

                    char cell = matrix[nr][nc];

                    if (cell == '#') {
                        blocked = true;
                        break;
                    }

                    if (cell == this->symbol)
                        ++ai_count;
                    else if (cell == opponent_symbol)
                        ++opponent_count;
                }

                if (blocked || (ai_count > 0 && opponent_count > 0))
                    continue;

                if (ai_count == 1)
                    score += 2;
                else if (ai_count == 2)
                    score += 12;
                else if (ai_count == 3)
                    score += 80;

                if (opponent_count == 1)
                    score -= 2;
                else if (opponent_count == 2)
                    score -= 15;
                else if (opponent_count == 3)
                    score -= 100;
            }
        }
    }

    return score;
}

int ObstaclesAIPlayer::minimax(
    const bgf::Board<char>& current_board,
    int depth,
    bool maximizing
) const {
    bgf::Player<char> ai_player("AI", this->symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);

    if (current_board.is_win(ai_player))
        return 100000 + depth;

    if (current_board.is_win(opponent))
        return -100000 - depth;

    if (depth == 0)
        return evaluate(current_board);

    char current_symbol = maximizing ? this->symbol : opponent_symbol;
    vector<bgf::Move<char>> moves = current_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return evaluate(current_board);

    if (maximizing) {
        int best_score = numeric_limits<int>::min();

        for (const auto& move : moves) {
            auto new_board = current_board.clone();

            if (!new_board || !new_board->update_board(move))
                continue;

            int score = minimax(*new_board, depth - 1, false);
            best_score = max(best_score, score);
        }

        return best_score;
    }

    int best_score = numeric_limits<int>::max();

    for (const auto& move : moves) {
        auto new_board = current_board.clone();

        if (!new_board || !new_board->update_board(move))
            continue;

        int score = minimax(*new_board, depth - 1, true);
        best_score = min(best_score, score);
    }

    return best_score;
}

optional<bgf::Move<char>> ObstaclesAIPlayer::choose_move() {
    const bgf::Board<char>* current_board = this->get_board_ptr();

    if (!current_board)
        return nullopt;

    vector<bgf::Move<char>> moves =
        current_board->get_valid_moves(this->symbol);

    if (moves.empty())
        return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {
        auto new_board = current_board->clone();

        if (!new_board || !new_board->update_board(move))
            continue;

        int score = minimax(*new_board, 2, false);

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
    cout << "Choose " << label << " type:\n"
         << "1. Human\n"
         << "2. Random Computer\n"
         << "3. Smart AI\n> ";

    int choice = 0;

    while (!(cin >> choice) || choice < 1 || choice > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1, 2, or 3: ";
    }

    if (choice == 2)
        return bgf::PlayerType::RANDOM;

    if (choice == 3)
        return bgf::PlayerType::AI;

    return bgf::PlayerType::HUMAN;
}

array<shared_ptr<bgf::Player<char>>, 2> ObstaclesConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol)
        -> shared_ptr<bgf::Player<char>> {

        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_type_no_ai(label);

        if (type == bgf::PlayerType::RANDOM)
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);

        if (type == bgf::PlayerType::AI)
            return make_shared<ObstaclesAIPlayer>(name, symbol);

        return make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

optional<bgf::Move<char>> ObstaclesConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {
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
