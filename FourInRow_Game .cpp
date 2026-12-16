
#include "FourInRow_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>
using namespace std;

FourInRowBoard::FourInRowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourInRowBoard::lowest_empty_row(int col) const {
    if (col < 0 || col >= columns)
        return -1;

    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == BLANK)
            return r;
    }

    return -1;
}

bool FourInRowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (sym == BLANK)
        return false;

    int row = lowest_empty_row(col);

    if (row == -1)
        return false;

    board[row][col] = sym;
    ++n_moves;

    return true;
}

bool FourInRowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();

    if (col < 0 || col >= columns)
        return false;

    for (int r = 0; r < rows; ++r) {
        if (board[r][col] != BLANK) {
            board[r][col] = BLANK;
            --n_moves;
            return true;
        }
    }

    return false;
}

bool FourInRowBoard::is_win(const bgf::Player<char>& player) const {
    char s = player.get_symbol();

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

                    if (!in_bounds(nr, nc) || board[nr][nc] != s)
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

bool FourInRowBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == rows * columns && !is_win(player);
}

unique_ptr<bgf::Board<char>> FourInRowBoard::clone() const {
    return make_unique<FourInRowBoard>(*this);
}

vector<bgf::Move<char>> FourInRowBoard::get_valid_moves(char symbol) const {
    vector<bgf::Move<char>> moves;

    for (int c = 0; c < columns; ++c) {
        int row = lowest_empty_row(c);

        if (row != -1)
            moves.emplace_back(row, c, symbol);
    }

    return moves;
}

FourInRowAIPlayer::FourInRowAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent_symbol(symbol == 'X' ? 'O' : 'X') {
}

int FourInRowAIPlayer::evaluate(const bgf::Board<char>& current_board) const {
    bgf::Player<char> ai_player("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);

    if (current_board.is_win(ai_player))
        return 100000;

    if (current_board.is_win(opponent))
        return -100000;

    if (current_board.is_draw(ai_player))
        return 0;

    const auto& matrix = current_board.get_board_matrix();

    int score = 0;
    int center_column = current_board.get_columns() / 2;

    for (int r = 0; r < current_board.get_rows(); ++r) {
        if (matrix[r][center_column] == symbol)
            score += 6;
        else if (matrix[r][center_column] == opponent_symbol)
            score -= 6;
    }

    static const int directions[4][2] = {
        {0, 1}, {1, 0}, {1, 1}, {1, -1}
    };

    for (int r = 0; r < current_board.get_rows(); ++r) {
        for (int c = 0; c < current_board.get_columns(); ++c) {
            for (const auto& d : directions) {
                int ai_count = 0;
                int opponent_count = 0;
                int empty_count = 0;

                for (int k = 0; k < 4; ++k) {
                    int nr = r + k * d[0];
                    int nc = c + k * d[1];

                    if (nr < 0 || nr >= current_board.get_rows() ||
                        nc < 0 || nc >= current_board.get_columns()) {
                        empty_count = -1;
                        break;
                    }

                    char cell = matrix[nr][nc];

                    if (cell == symbol)
                        ++ai_count;
                    else if (cell == opponent_symbol)
                        ++opponent_count;
                    else
                        ++empty_count;
                }

                if (empty_count == -1 || (ai_count > 0 && opponent_count > 0))
                    continue;

                if (ai_count == 3 && empty_count == 1)
                    score += 100;
                else if (ai_count == 2 && empty_count == 2)
                    score += 15;
                else if (ai_count == 1 && empty_count == 3)
                    score += 2;

                if (opponent_count == 3 && empty_count == 1)
                    score -= 120;
                else if (opponent_count == 2 && empty_count == 2)
                    score -= 18;
                else if (opponent_count == 1 && empty_count == 3)
                    score -= 2;
            }
        }
    }

    return score;
}

int FourInRowAIPlayer::minimax(
    const bgf::Board<char>& current_board,
    int depth,
    bool maximizing,
    int alpha,
    int beta
) const {
    bgf::Player<char> ai_player("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);

    if (current_board.is_win(ai_player))
        return 100000 + depth;

    if (current_board.is_win(opponent))
        return -100000 - depth;

    if (current_board.is_draw(ai_player) || depth == 0)
        return evaluate(current_board);

    char current_symbol = maximizing ? symbol : opponent_symbol;

    auto moves = current_board.get_valid_moves(current_symbol);

    if (moves.empty())
        return evaluate(current_board);

    if (maximizing) {
        int best_score = numeric_limits<int>::min();

        for (const auto& move : moves) {
            auto new_board = current_board.clone();

            if (!new_board || !new_board->update_board(move))
                continue;

            int score = minimax(*new_board, depth - 1, false, alpha, beta);

            best_score = max(best_score, score);
            alpha = max(alpha, best_score);

            if (beta <= alpha)
                break;
        }

        return best_score;
    }

    int best_score = numeric_limits<int>::max();

    for (const auto& move : moves) {
        auto new_board = current_board.clone();

        if (!new_board || !new_board->update_board(move))
            continue;

        int score = minimax(*new_board, depth - 1, true, alpha, beta);

        best_score = min(best_score, score);
        beta = min(beta, best_score);

        if (beta <= alpha)
            break;
    }

    return best_score;
}

optional<bgf::Move<char>> FourInRowAIPlayer::choose_move() {
    const bgf::Board<char>* current_board = get_board_ptr();

    if (!current_board)
        return nullopt;

    auto moves = current_board->get_valid_moves(symbol);

    if (moves.empty())
        return nullopt;

    int best_score = numeric_limits<int>::min();
    optional<bgf::Move<char>> best_move;

    for (const auto& move : moves) {
        auto new_board = current_board->clone();

        if (!new_board || !new_board->update_board(move))
            continue;

        int score = minimax(
            *new_board,
            4,
            false,
            numeric_limits<int>::min(),
            numeric_limits<int>::max()
        );

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

FourInRowConsoleUI::FourInRowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType FourInRowConsoleUI::prompt_type_no_ai(const string& label) {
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

array<shared_ptr<bgf::Player<char>>, 2> FourInRowConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol)
        -> shared_ptr<bgf::Player<char>> {

        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_type_no_ai(label);

        if (type == bgf::PlayerType::RANDOM)
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);

        if (type == bgf::PlayerType::AI)
            return make_shared<FourInRowAIPlayer>(name, symbol);

        return make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player 1 (X)", 'X'),
        create_player("Player 2 (O)", 'O')
    };
}

optional<bgf::Move<char>> FourInRowConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {
    int col;

    cout << "\n" << player.get_name() << " (" << player.get_symbol()
         << "), enter column (0 to 6): ";

    while (!(cin >> col) || col < 0 || col > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a column between 0 and 6: ";
    }

    return bgf::Move<char>(0, col, player.get_symbol());
}
