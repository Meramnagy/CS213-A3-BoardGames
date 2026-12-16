#include "Word_Game.h"
#include <fstream>
#include <iostream>
#include <cctype>
#include <string>
// ==================== WordBoard ====================
WordBoard::WordBoard()
    : bgf::Board<char>(3, 3, BLANK) {
    std::ifstream word_file("dic.txt");
    std::string word;
    while (word_file >> word) {
        for(char& c : word) {
            c = std::toupper(c);
        }
        words.insert(word);
    }
}
bool WordBoard::update_board(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();
    char sym = move.get_symbol();

    if (!in_bounds(x, y) || board[x][y] != BLANK|| !std::isalpha(sym) ) {
        return false;
    }

    board[x][y] = sym;
    ++n_moves;
    return true;
}
bool WordBoard::undo_move(const bgf::Move<char>& move) {
    int x = move.get_x();
    int y = move.get_y();

    if (!in_bounds(x, y) || board[x][y] == BLANK) {
        return false;
    }

    board[x][y] = BLANK;
    --n_moves;
    return true;
}
bool WordBoard::has_word() const{
    for(int i=0; i<3;i++) {
            std::string s={board[i][0],board[i][1],board[i][2]}; 
            if(words.count(s)>0){
                return true;
            }
            std::string s2={board[0][i],board[1][i],board[2][i]};
            if(words.count(s2)>0){
                return true;
            }
    }
    std::string s3={board[0][0],board[1][1],board[2][2]};
    if(words.count(s3)>0){
        return true;
    }
    std::string s4={board[0][2],board[1][1],board[2][0]};
    if(words.count(s4)>0){
        return true;
    }
    return false;
}

bool WordBoard::is_win(const bgf::Player<char>& player) const {
    return has_word();
 } 

bool WordBoard::is_draw(const bgf::Player<char>& player) const {
    return n_moves == 9 && !has_word();
 } 

 std::unique_ptr<bgf::Board<char>> WordBoard::clone() const {
    return std::make_unique<WordBoard>(*this);
}

std::vector<bgf::Move<char>> WordBoard::get_valid_moves(char symbol) const {
    std::vector<bgf::Move<char>> valid_moves;
    for(int i=0;i<3;++i) {
        for(int j=0;j<3;++j) {
            if(board[i][j] == BLANK) {
                for(char c='A';c<='Z';++c){
                    valid_moves.emplace_back(i, j, c);
                }
            }
        }
    }
    return valid_moves;
}

WordConsoleUI::WordConsoleUI() : bgf::ConsoleUI<char>(3) {}
        std::array<std::shared_ptr<bgf::Player<char>>, 2> WordConsoleUI::setup_players(){
            std::string name1 = prompt_player_name("Player 1");
            bgf:: PlayerType type1 =prompt_player_type("Player 1");
            std::shared_ptr<bgf::Player<char>> p1;
            if(type1==bgf::PlayerType::HUMAN) {
                p1 = std::make_shared<bgf::Player<char>>(name1, 'X',type1 );
            } else {
                p1 = std::make_shared<bgf::RandomPlayer<char>>(name1, 'X');
            }
            std::string name2 = prompt_player_name("Player 2");
            bgf::PlayerType type2= prompt_player_type("Player2");
            std::shared_ptr<bgf::Player<char>> p2;
            if(type2== bgf::PlayerType::HUMAN) {
                p2 = std::make_shared<bgf::Player<char>>(name2, 'O', type2 );
            } else {
                p2 = std::make_shared<bgf::RandomPlayer<char>>(name2, 'O');
            }
            return{p1,p2};
        }
        std::optional<bgf::Move<char>> WordConsoleUI::get_human_move(const bgf::Player<char>& player) {
            int x,y;
            char letter;
            std::cout << player.get_name() << " (" << player.get_symbol() << "), enter your move (row, column, letter): ";
            std::cin>>x>>y>>letter;
            if (!std::cin) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input. Please enter row, column and a letter\n";
            return std::nullopt;
        }
        return std::make_optional<bgf::Move<char>>(x, y, std::toupper(letter));         
    }
    




        










