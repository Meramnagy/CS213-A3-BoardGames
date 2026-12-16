#include "FiveByFive_Game.h"
#include <algorithm>
#include <iostream>
#include <limits>
// ==================== FiveByFiveBoard ====================
FiveByFiveBoard::FiveByFiveBoard()
    : bgf::Board<char>(5, 5, BLANK) {
}
bool FiveByFiveBoard::update_board(const bgf::Move<char>& move) {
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
bool FiveByFiveBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
int FiveByFiveBoard::count_lines(char symbol) const {
    int count = 0;
    for(int i=0;i<=4;++i) {
        for(int j=0;j<=4;++j) {
            if(in_bounds(i,j+2) && board[i][j]==symbol && board[i][j+1]==symbol && board[i][j+2]==symbol ) {
                count++;
            }
            if(in_bounds(i+2,j) && board[i+2][j]==symbol && board[i+1][j]==symbol && board[i][j]==symbol ) {
                count++;
            }
            if(in_bounds(i+2,j+2) && board[i+2][j+2]==symbol && board[i+1][j+1]==symbol && board[i][j]==symbol ) {
                count++;
            }
            if(in_bounds(i+2,j-2) && board[i+2][j-2]==symbol && board[i+1][j-1]==symbol && board[i][j]==symbol ) {
                count++;
            }
        }
    }
    return count;
}
bool FiveByFiveBoard::is_win(const bgf::Player<char>& player) const {  
    if(n_moves<24) {
        return false;
    }
    char p = player.get_symbol();
    char opponent = (p == 'X') ? 'O' : 'X';
    return count_lines(p) > count_lines(opponent);
} 


bool FiveByFiveBoard::is_lose(const bgf::Player<char>& player) const {  
    if(n_moves<24) {
        return false;
    }
    char p = player.get_symbol();
    char opponent = (p == 'X') ? 'O' : 'X';
    return count_lines(p) < count_lines(opponent);
} 

bool FiveByFiveBoard::is_draw(const bgf::Player<char>& player) const {  
    if(n_moves<24) {
        return false;
    }
    char p = player.get_symbol();
    char opponent = (p == 'X') ? 'O' : 'X';
    return count_lines(p) == count_lines(opponent);
}
std::unique_ptr<bgf::Board<char>> FiveByFiveBoard::clone() const {
    return std::make_unique<FiveByFiveBoard>(*this);
}
std::vector<bgf::Move<char>> FiveByFiveBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;
    for(int i=0;i<5;++i) {
        for(int j=0;j<5;++j) {
            if(board[i][j] == BLANK) {
                valid_moves.emplace_back(i, j, symbol);
            }
        }
    }
    return valid_moves;
}

FiveByFiveConsoleUI::FiveByFiveConsoleUI() : bgf::ConsoleUI<char>(3) {}
std::array<std::shared_ptr<bgf::Player<char>>, 2> FiveByFiveConsoleUI::setup_players() {
    auto create_player = [this](const std::string& label, char symbol) -> std::shared_ptr<bgf::Player<char>> {
        std::string name = prompt_player_name(label);
        std::cout << "Choose " << label << " type:\n1. Human\n2. Random Computer\n> ";
        int choice = 0;
        while (!(std::cin >> choice) || choice < 1 || choice > 2) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1 or 2: ";
        }
        if (choice == 2)
            return std::make_shared<bgf::RandomPlayer<char>>(name, symbol);
        return std::make_shared<bgf::Player<char>>(name, symbol, bgf::PlayerType::HUMAN);
    };

    return { create_player("Player 1 (X)", 'X'), create_player("Player 2 (O)", 'O') };
}

    std::optional<bgf::Move<char>> FiveByFiveConsoleUI::get_human_move(const bgf::Player<char>& player) {
        int x, y;
        std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row and column): ";
        std::cin >> x >> y;
        if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter two integers for row and column.\n";
            return std::nullopt;
        }
        return std::make_optional<bgf::Move<char>>(x, y, player.get_symbol());         
    }
