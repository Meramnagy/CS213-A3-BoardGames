
#include "SUS_Game.h"
#include <iostream>
#include <limits>
#include <algorithm>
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
        {{0,0},{0,1},{0,2}},
        {{1,0},{1,1},{1,2}},
        {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}},
        {{0,1},{1,1},{2,1}},
        {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}},
        {{0,2},{1,1},{2,0}}
    };

    int count = 0;

    for (const auto& line : lines) {
        bool contains_cell = false;

        for (const auto& cell : line) {
            if (cell[0] == x && cell[1] == y)
                contains_cell = true;
        }

        if (!contains_cell)
            continue;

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

    if (!in_bounds(x, y) || board[x][y] != BLANK)
        return false;

    if (sym != 'S' && sym != 'U')
        return false;

    board[x][y] = sym;
    ++n_moves;

    score_ref(sym) += count_sus_through(x, y);

    return true;
}

bool SUSBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK)
        return false;

    score_ref(board[x][y]) -= count_sus_through(x, y);

    board[x][y] = BLANK;
    --n_moves;

    return true;
}

bool SUSBoard::is_win(const bgf::Player<char>& player) const {
    if (!board_full())
        return false;

    char me = player.get_symbol();
    char other = (me == 'S') ? 'U' : 'S';

    return get_score(me) > get_score(other);
}

bool SUSBoard::is_lose(const bgf::Player<char>& player) const {
    if (!board_full())
        return false;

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
            if (board[i][j] == BLANK)
                moves.emplace_back(i, j, symbol);
        }
    }

    return moves;
}

SUSAIPlayer::SUSAIPlayer(string name, char symbol)
    : bgf::Player<char>(name, symbol, bgf::PlayerType::AI),
      opponent_symbol(symbol == 'S' ? 'U' : 'S') {
}

int SUSAIPlayer::evaluate(const bgf::Board<char>& current_board) const {
    const auto& matrix = current_board.get_board_matrix();

    int score = 0;

    bgf::Player<char> ai_player("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);

    if (current_board.is_win(ai_player))
        return 100000;

    if (current_board.is_lose(ai_player))
        return -100000;

    if (current_board.is_draw(ai_player))
        return 0;

    auto sus_board = dynamic_cast<const SUSBoard*>(&current_board);

    if (sus_board)
        score += (sus_board->get_score(symbol) - sus_board->get_score(opponent_symbol)) * 100;

    static const int lines[8][3][2] = {
        {{0,0},{0,1},{0,2}},
        {{1,0},{1,1},{1,2}},
        {{2,0},{2,1},{2,2}},
        {{0,0},{1,0},{2,0}},
        {{0,1},{1,1},{2,1}},
        {{0,2},{1,2},{2,2}},
        {{0,0},{1,1},{2,2}},
        {{0,2},{1,1},{2,0}}
    };

    for (const auto& line : lines) {
        int ai_matches = 0;
        int opponent_matches = 0;
        bool ai_possible = true;
        bool opponent_possible = true;

        for (int i = 0; i < 3; ++i) {
            char cell = matrix[line[i][0]][line[i][1]];
            char expected = (i == 1) ? 'U' : 'S';

            if (cell != ' ' && cell != expected) {
                ai_possible = false;
                opponent_possible = false;
            }

            if (cell == expected)
                ++ai_matches;
        }

        if (ai_possible)
            score += ai_matches * ai_matches * 8;

        for (int i = 0; i < 3; ++i) {
            char cell = matrix[line[i][0]][line[i][1]];
            char expected = (i == 1) ? 'U' : 'S';

            if (cell != ' ' && cell != expected)
                opponent_possible = false;

            if (cell == expected)
                ++opponent_matches;
        }

        if (opponent_possible)
            score -= opponent_matches * opponent_matches * 8;
    }

    return score;
}

int SUSAIPlayer::minimax(
    const bgf::Board<char>& current_board,
    int depth,
    bool maximizing,
    int alpha,
    int beta
) const {
    if (depth == 0)
        return evaluate(current_board);

    bgf::Player<char> ai_player("AI", symbol, bgf::PlayerType::AI);
    bgf::Player<char> opponent("Opponent", opponent_symbol, bgf::PlayerType::HUMAN);

    if (current_board.is_win(ai_player) ||
        current_board.is_lose(ai_player) ||
        current_board.is_draw(ai_player)) {
        return evaluate(current_board);
    }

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

optional<bgf::Move<char>> SUSAIPlayer::choose_move() {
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
            5,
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

SUSConsoleUI::SUSConsoleUI()
    : bgf::ConsoleUI<char>(3) {
}

bgf::PlayerType SUSConsoleUI::prompt_type_no_ai(const string& label) {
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

array<shared_ptr<bgf::Player<char>>, 2> SUSConsoleUI::setup_players() {
    auto create_player = [this](const string& label, char symbol)
        -> shared_ptr<bgf::Player<char>> {

        string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_type_no_ai(label);

        if (type == bgf::PlayerType::RANDOM)
            return make_shared<bgf::RandomPlayer<char>>(name, symbol);

        if (type == bgf::PlayerType::AI)
            return make_shared<SUSAIPlayer>(name, symbol);

        return make_shared<bgf::Player<char>>(
            name, symbol, bgf::PlayerType::HUMAN
        );
    };

    return {
        create_player("Player 1 (S)", 'S'),
        create_player("Player 2 (U)", 'U')
    };
}

optional<bgf::Move<char>> SUSConsoleUI::get_human_move(
    const bgf::Player<char>& player
) {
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
