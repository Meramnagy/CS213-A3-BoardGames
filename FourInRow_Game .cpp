#include "FourInRow_Game.h"
#include <iostream>
#include <limits>
using namespace std;

FourInRowBoard::FourInRowBoard()
    : bgf::Board<char>(6, 7, BLANK) {
}

int FourInRowBoard::lowest_empty_row(int col) const {
    if (col < 0 || col >= columns) return -1;

    for (int r = rows - 1; r >= 0; --r) {
        if (board[r][col] == BLANK) return r;
    }
    return -1;
}

bool FourInRowBoard::update_board(const bgf::Move<char>& move) {
    int col = move.get_y();
    char sym = move.get_symbol();

    if (sym == BLANK) return false;

    int row = lowest_empty_row(col);
    if (row == -1) return false;

    board[row][col] = sym;
    ++n_moves;
    return true;
}

bool FourInRowBoard::undo_move(const bgf::Move<char>& move) {
    int col = move.get_y();
    if (col < 0 || col >= columns) return false;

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
    static const int directions[4][2] = { {0, 1}, {1, 0}, {1, 1}, {1, -1} };

    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            for (const auto& d : directions) {
                int k = 0;
                while (k < 4) {
                    int nr = r + k * d[0];
                    int nc = c + k * d[1];
                    if (!in_bounds(nr, nc) || board[nr][nc] != s) break;
                    ++k;
                }
                if (k == 4) return true;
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
        if (row != -1) {
            moves.emplace_back(row, c, symbol);
        }
    }
    return moves;
}

FourInRowConsoleUI::FourInRowConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType FourInRowConsoleUI::prompt_type_no_ai(const string& label) {
    cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n> ";
    int choice = 0;
    while (!(cin >> choice) || choice < 1 || choice > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }
    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

array<shared_ptr<bgf::Player<char>>, 2> FourInRowConsoleUI::setup_players() {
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

optional<bgf::Move<char>> FourInRowConsoleUI::get_human_move(const bgf::Player<char>& player) {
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
