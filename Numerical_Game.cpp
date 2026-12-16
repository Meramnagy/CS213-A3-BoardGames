#include "Numerical_Game.h"
#include <algorithm>
#include <iomanip>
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

// ==================== NumericalConsoleUI ====================

NumericalConsoleUI::NumericalConsoleUI()
    : bgf::ConsoleUI<int>(3) {
}

std::array<std::shared_ptr<bgf::Player<int>>, 2> NumericalConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, int symbol) -> std::shared_ptr<bgf::Player<int>> {
        std::string name = prompt_player_name(label);
        if (!std::cin) throw InputClosed{};
        bgf::PlayerType type = prompt_type_no_ai(label);
        if (type == bgf::PlayerType::RANDOM)
            return std::make_shared<bgf::RandomPlayer<int>>(name, symbol);
        return std::make_shared<bgf::Player<int>>(name, symbol, bgf::PlayerType::HUMAN);
    };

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
        if (std::cin.eof()) throw InputClosed{};
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input. Please enter three numbers: ";
    }

    return bgf::Move<int>(x, y, number);
}

bgf::PlayerType NumericalConsoleUI::prompt_type_no_ai(const std::string& label) {
    std::cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n> ";
    int choice = 0;
    while (!(std::cin >> choice) || choice < 1 || choice > 2) {
        if (std::cin.eof()) throw InputClosed{};
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid choice. Enter 1 or 2: ";
    }
    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

void NumericalConsoleUI::display_board_matrix(const std::vector<std::vector<int>>& matrix) const {
    if (matrix.empty() || matrix[0].empty()) return;
    int rows = (int)matrix.size(), cols = (int)matrix[0].size();

    std::cout << "\n    ";
    for (int j = 0; j < cols; ++j) std::cout << std::setw(cell_width + 1) << j;
    std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";

    for (int i = 0; i < rows; ++i) {
        std::cout << std::setw(2) << i << " |";
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] == 0) std::cout << std::string(cell_width, ' ') << " |";
            else                   std::cout << std::setw(cell_width) << matrix[i][j] << " |";
        }
        std::cout << "\n   " << std::string((cell_width + 2) * cols, '-') << "\n";
    }
    std::cout << std::endl;
}
