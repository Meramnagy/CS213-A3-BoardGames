#include "SUS_Game.h"
#include <iostream>
#include <limits>
using namespace std;

SUSBoard::SUSBoard()
    : bgf::Board<char>(3, 3, BLANK) {
}

bool SUSBoard::board_full() const {
    return n_moves == rows * columns;
}

int& SUSBoard::score_ref(char symbol) {
    return (symbol == 'S') ? score_s : score_u;
}

int SUSBoard::get_score(char symbol) const {
    return (symbol == 'S') ? score_s : score_u;
}

int SUSBoard::count_sus_through(int x, int y) const {
    static const int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}}, {{1,0},{1,1},{1,2}}, {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}}, {{0,1},{1,1},{2,1}}, {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}}, {{0,2},{1,1},{2,0}}
    };

    int count = 0;
    for (const auto& line : lines) {
        bool contains_cell = false;
        for (const auto& cell : line) {
            if (cell[0] == x && cell[1] == y) contains_cell = true;
        }
        if (!contains_cell) continue;

        if (board[line[0][0]][line[0][1]] == 'S' &&
            board[line[1][0]][line[1][1]] == 'U' &&
            board[line[2][0]][line[2][1]] == 'S') {
            ++count;
        }
    }
    return count;
}

bool SUSBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK) return false;
    if (sym != 'S' && sym != 'U') return false;

    board[x][y] = sym;
    ++n_moves;
    score_ref(sym) += count_sus_through(x, y);
    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) return false;

    score_ref(board[x][y]) -= count_sus_through(x, y);
    board[x][y] = BLANK;
    --n_moves;
    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (!board_full()) return false;
    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return get_score(me) > get_score(other);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (!board_full()) return false;
    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';
    return get_score(me) < get_score(other);
}

bool SUSBoard::is_draw(const bgf::Player<char>&) const {
    return board_full() && score_s == score_u;
}

unique_ptr<bgf::Board<char>> SUSBoard::clone() const {
    return make_unique<SUSBoard>(*this);
}

vector<bgf::Move<char>> SUSBoard::get_valid_moves(char symbol) const {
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

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType SUSConsoleUI::prompt_type_no_ai(const string& label) {
    cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n> ";
    int choice = 0;
    while (!(cin >> choice) || choice < 1 || choice > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid choice. Enter 1 or 2: ";
    }
    return (choice == 2) ? bgf::PlayerType::RANDOM : bgf::PlayerType::HUMAN;
}

array<shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol) -> shared_ptr<bgf::Player<char>> {
        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_type_no_ai(label);

        if (type == bgf::PlayerType::RANDOM)
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);
        return make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}

optional<bgf::Move<char>> SUSConsoleUI::get_human_move(const bgf::Player<char>& player) {
    int x, y;
    cout << "\n" << player.get_name() << " (" << player.get_symbol()
        << "), enter row and column (0 to 2): ";

    while (!(cin >> x >> y) || x < 0 || x > 2 || y < 0 || y > 2) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter two numbers between 0 and 2: ";
    }

    return bgf::Move<char>(x, y, player.get_symbol());
}
