#pragma once
#include "BoardGame_Framework.h"

class DiamondBoard : public bgf::Board<char> {
public:
    DiamondBoard();
    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
    bool has_won(char symbol) const;
};

class DiamondSmartPlayer : public bgf::Player<char> {
public:
    DiamondSmartPlayer(std::string name, char symbol);
    std::optional<bgf::Move<char>> choose_move() override;
private:
    int search(DiamondBoard& b, char s, int depth, int alpha, int beta);
};

class DiamondUI : public bgf::ConsoleUI<char> {
public:
    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
