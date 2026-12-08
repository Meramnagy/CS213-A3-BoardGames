#include "Numerical_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>

// ==================== NumericalBoard ====================

NumericalBoard::NumericalBoard()
    : bgf::Board<int>(3, 3, BLANK) {
}

bool NumericalBoard::is_used(int number) const {
    for (const auto& row : board) {
        for (int cell : row) {
            if (cell == number) return true;
        }
    }
    return false;
}

bool NumericalBoard::update_board(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();
    int number = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (number < 1 || number > 9 || is_used(number)) return false;

    // Odd player moves first, so the parity must match the turn
    int expected_parity = (n_moves % 2 == 0) ? 1 : 0;
    if (number % 2 != expected_parity) return false;

    board[x][y] = number;
    ++n_moves;
    return true;
}

bool NumericalBoard::undo_move(const bgf::Move<int>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK || board[x][y] != move.get_symbol()) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

// A winning line may mix odd and even numbers, so it does not depend on the player.
// The engine calls this right after a move, so whoever completed the line wins.
bool NumericalBoard::is_win(const bgf::Player<int>&) const {
    auto wins = [](int a, int b, int c) {
        return a != BLANK && b != BLANK && c != BLANK && a + b + c == 15;
    };

    for (int i = 0; i < 3; ++i) {
        if (wins(board[i][0], board[i][1], board[i][2]) ||
            wins(board[0][i], board[1][i], board[2][i])) {
            return true;
        }
    }

    return wins(board[0][0], board[1][1], board[2][2]) ||
        wins(board[0][2], board[1][1], board[2][0]);
}

bool NumericalBoard::is_draw(const bgf::Player<int>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<int>> NumericalBoard::clone() const {
    return std::make_unique<NumericalBoard>(*this);
}

// symbol: 1 (or any odd) = odd player, 2 (or any even) = even player
std::vector<bgf::Move<int>> NumericalBoard::get_valid_moves(int symbol) const {
    std::vector<bgf::Move<int>> moves;
    int first = (symbol % 2 == 1) ? 1 : 2;

    for (int number = first; number <= 9; number += 2) {
        if (is_used(number)) continue;

        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < columns; ++j) {
                if (board[i][j] == BLANK) {
                    moves.emplace_back(i, j, number);
                }
            }
        }
    }
    return moves;
}

// ==================== NumericalMinimaxPlayer ====================

NumericalMinimaxPlayer::NumericalMinimaxPlayer(std::string name, int symbol)
    : bgf::Player<int>(std::move(name), symbol, bgf::PlayerType::AI) {
}

// Same idea as XO's minimax. alpha-beta only skips branches that cannot change
// the result; without it this game is too slow to search.
int NumericalMinimaxPlayer::minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing,
    int alpha, int beta) const {
    // The player who just moved is the one who could have completed a line
    if (sim_board.is_win(*this)) return is_maximizing ? depth - 10 : 10 - depth;
    if (sim_board.is_draw(*this)) return 0;

    int turn_symbol = is_maximizing ? this->symbol : 3 - this->symbol;
    int best_score = is_maximizing ? -100 : 100;

    for (const auto& move : sim_board.get_valid_moves(turn_symbol)) {
        sim_board.update_board(move);
        int score = minimax(sim_board, depth + 1, !is_maximizing, alpha, beta);
        sim_board.undo_move(move);

        if (is_maximizing) {
            best_score = std::max(best_score, score);
            alpha = std::max(alpha, score);
        }
        else {
            best_score = std::min(best_score, score);
            beta = std::min(beta, score);
        }
        if (alpha >= beta) break;
    }
    return best_score;
}

std::optional<bgf::Move<int>> NumericalMinimaxPlayer::choose_move() {
    const bgf::Board<int>* board = this->get_board_ptr();
    if (!board) return std::nullopt;

    std::unique_ptr<bgf::Board<int>> sim_board = board->clone();
    if (!sim_board) return std::nullopt;

    int best_score = -100;
    std::optional<bgf::Move<int>> best_move = std::nullopt;

    for (const auto& move : sim_board->get_valid_moves(this->symbol)) {
        sim_board->update_board(move);
        int score = minimax(*sim_board, 0, false, best_score, 100);
        sim_board->undo_move(move);

        if (score > best_score) {
            best_score = score;
            best_move = move;
        }
    }

    return best_move;
}

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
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

    // Braced initialization keeps the order: Player 1 is asked first
    return { {
        create_player("Player 1 (odd)", 1),
        create_player("Player 2 (even)", 2)
    } };
}

std::optional<bgf::Move<int>> NumericalConsoleUI::get_human_move(const bgf::Player<int>& player) {
    std::cout << "\n" << player.get_name()
        << ((player.get_symbol() == 1) ? " (odd)" : " (even)")
        << ", enter row, column and number: ";

    int x, y, number;
    while (!(std::cin >> x >> y >> number)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter three numbers: ";
    }

    // Range, occupied cell, used number and parity are checked by the board
    return bgf::Move<int>(x, y, number);
}
