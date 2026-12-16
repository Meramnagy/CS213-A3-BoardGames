#include "FourByFour_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
// ==================== FourByFourBoard ====================
FourByFourBoard::FourByFourBoard()
    : bgf::Board<char>(4, 4, BLANK) {
        board[0][0] = 'O';
        board[0][1] = 'X';
        board[0][2] = 'O';
        board[0][3] = 'X';
        board[3][0] = 'X';
        board[3][1] = 'O';  
        board[3][2] = 'X';
        board[3][3] = 'O';

    }
    bool FourByFourBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    auto origin = move.get_origin();

    if (!origin.has_value()) {
        return false;
    }

    int from_x = origin->first;
    int from_y = origin->second;

    if (!in_bounds(x, y) || !in_bounds(from_x, from_y)) {
        return false;
    }

    if (board[from_x][from_y] != sym || board[x][y] != BLANK) {
        return false;
    }

    int distance = abs(x - from_x) + abs(y - from_y);

    if (distance != 1) {
        return false;
    }

    board[from_x][from_y] = BLANK;
    board[x][y] = sym;
    ++n_moves;

    return true;
}

bool FourByFourBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();
    auto origin = move.get_origin();

    if (!origin.has_value()) {
        return false;
    }

    int from_x = origin->first;
    int from_y = origin->second;

    if (!in_bounds(x, y) || !in_bounds(from_x, from_y)) {
        return false;
    }

    if (board[x][y] != sym || board[from_x][from_y] != BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    board[from_x][from_y] = sym;
    --n_moves;

    return true;
}

bool FourByFourBoard::is_win(const bgf::Player<char>& player) const {
    char sym = player.get_symbol();
    const int directions[4][2] = {{0, 1}, {1, 0}, {1, 1}, {1, -1}};
for (int i = 0; i < rows; ++i) {
    for (int j = 0; j < columns; ++j) {
        if (board[i][j] != sym) {
            continue;
        }
        for (int d=0; d < 4; ++d) {
            int dx =directions[d][0];
            int dy=directions[d][1];

            int x2=i+dx;
            int y2=j+dy;

            int x3=i+2*dx;
            int y3=j+2*dy;
            if(in_bounds(x2,y2) && in_bounds(x3,y3)){
                if (board[x2][y2]==sym&& board[x3][y3]==sym) {
                    return true;
                }
            }
        }
    }
}
return false;
}
bool FourByFourBoard::is_draw(const bgf::Player<char>& player) const {
    return false;
}
std::unique_ptr<bgf::Board<char>> FourByFourBoard::clone() const {
    return std::make_unique<FourByFourBoard>(*this);
}
std::vector<bgf::Move<char>> FourByFourBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> moves;
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};
    for(int i=0;i<rows;++i){
        for(int j=0;j<columns;++j){
            if(board[i][j] !=symbol){
                continue;
            }
                for(int k=0;k<4;++k){
                    int new_x=i+dx[k];
                    int new_y=j+dy[k];
                    if(in_bounds(new_x,new_y)&&board[new_x][new_y]==BLANK){
                        moves.emplace_back(new_x,new_y,symbol,i,j);
                    }
                }
            }
        }
        return moves;
    }

FourByFourConsoleUI::FourByFourConsoleUI() : bgf::ConsoleUI<char>(3) {
}
std::array<std::shared_ptr<bgf::Player<char>>, 2> FourByFourConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol)-> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        bgf::PlayerType type = prompt_player_type(label);
        switch (type) {
        case bgf::PlayerType::RANDOM:
        case bgf::PlayerType::AI:
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        case bgf::PlayerType::HUMAN:
        default:
            return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
        }
        };
return {create_player("Player 1", 'X'), create_player("Player 2", 'O')};
}
  
std::optional<bgf::Move<char>>FourByFourConsoleUI::get_human_move(const bgf::Player<char>& player) {

    int from_x, from_y;
    int to_x, to_y;

    std::cout << "\n" << player.get_name() << " (" << player.get_symbol() << ")\n";

    std::cout << "Enter the piece position (row column): ";

    while (!(std::cin >> from_x >> from_y) ||from_x < 0 || from_x > 3 ||from_y < 0 || from_y > 3) {

        std::cin.clear();
        std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n' );

        std::cout << "Invalid position. Enter values from 0 to 3: ";
    }

    std::cout << "Enter the destination position (row column): ";

    while (!(std::cin >> to_x >> to_y) ||to_x < 0 || to_x > 3 || to_y < 0 || to_y > 3) {

        std::cin.clear();
        std::cin.ignore( std::numeric_limits<std::streamsize>::max(), '\n' );

        std::cout << "Invalid position. Enter values from 0 to 3: ";
    }

    return bgf::Move<char>(to_x,to_y, player.get_symbol(), from_x, from_y );
}







