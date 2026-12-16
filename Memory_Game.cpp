#include "Memory_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
// ==================== MemoryBoard ====================

MemoryBoard::MemoryBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool MemoryBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}

bool MemoryBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool MemoryBoard::is_win(const bgf::Player<char>& player) const {
    char p = player.get_symbol();

    for (int i = 0; i < 3; ++i) {
        int count=0;
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == p) {
                count++;
            }
        }
        if (count == 3) {
            return true;
        }
    }
    for (int j = 0; j < 3; ++j) {
        int count=0;
        for (int i = 0; i < 3; ++i) {
            if (board[i][j] == p) {
                count++;
            }
        }
        if (count == 3) {
            return true;
        }
    }
    int count_diag1 = 0;
    for (int i = 0; i < 3; ++i) {
        if (board[i][i] == p) {
            count_diag1++;
        }
    }
    if (count_diag1 == 3) {
        return true;
    }
    int count_diag2 = 0;
    for (int i = 0; i < 3; ++i) {
        if (board[i][2 - i] == p) {
            count_diag2++;
        }
    }
    if (count_diag2 == 3) {
        return true;
    }
    return false;   
}

bool MemoryBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !is_win(player);
}

std::unique_ptr<bgf::Board<char>> MemoryBoard::clone() const {
    return std::make_unique<MemoryBoard>(*this);
}
std::vector<bgf::Move<char>> MemoryBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    moves.reserve(9 - n_moves);

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (board[i][j] == BLANK) {
                moves.emplace_back(i, j, symbol);
            }
        }
    }
    return moves;
}
std::vector<std::vector<char>> MemoryBoard::get_display_matrix() const {
    std::vector<std::vector<char>> display_matrix = board;

    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (display_matrix[i][j] != BLANK) {
                display_matrix[i][j] = BLANK;
            }
        }
    }
    return display_matrix;
}
   MemoryConsoleUI:: MemoryConsoleUI() : bgf::ConsoleUI<char>(3) {}
    std::array<std::shared_ptr<bgf::Player<char>>, 2> MemoryConsoleUI:: setup_players(){
        auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
            std::cout << "Is " << label << " a human or random player? (h/r): ";
            char type;
            std::cin >> type;
            if (type == 'h') {
                return std::make_shared<bgf::Player<char>>(label, symbol, bgf::PlayerType::HUMAN);
            bgf::PlayerType type= prompt_player_type(label);
            if (type == bgf::PlayerType::HUMAN) {
                return std::make_shared<bgf::Player<char>>(label, symbol, type);
            } else {
                return std::make_shared<bgf::RandomPlayer<char>>(label, symbol);
            }
        };

        auto player1 = create_player("Player 1", 'X');
        auto player2 = create_player("Player 2", 'O');

        return {player1, player2};
    }
    std::optional<bgf::Move<char>> MemoryConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
        while (!(std::cin >> x >> y)||x<0||x>2||y<0||y>2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two integers for row and column: ";
        }
        return bgf::Move<char>(x, y, player.get_symbol());
    }
    

   