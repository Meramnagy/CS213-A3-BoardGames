#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <cstdlib>

class DiamondBoard : public bgf::Board<char> {
public:
    DiamondBoard();
    static bool is_playable(int r, int c);
    bool update_board(const bgf::Move<char>& m) override;
    bool undo_move(const bgf::Move<char>& m) override;
    bool is_win(const bgf::Player<char>& p) const override;
    bool is_draw(const bgf::Player<char>& p) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char s) const override;
    bool has_won(char s) const;
    int score(char s) const;
private:
    void scan(char s, int best[2][4], int& total) const;
};

class SmartPlayer : public bgf::Player<char> {
public:
    SmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
private:
    int search(DiamondBoard& b, char s, int depth, int alpha, int beta);
};

class DiamondUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& p) override;
};
