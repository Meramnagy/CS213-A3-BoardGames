#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

// Numerical Tic-Tac-Toe
// A cell holds the number placed in it (0 = empty).
// A player's symbol only tells which set he owns: 1 = odd numbers, 2 = even numbers.
// A move's symbol is the actual number being placed.

class NumericalBoard : public bgf::Board<int> {
private:
    static constexpr int BLANK = 0;

    bool is_used(int number) const;

public:
    NumericalBoard();

    bool update_board(const bgf::Move<int>& move) override;
    bool undo_move(const bgf::Move<int>& move) override;
    bool is_win(const bgf::Player<int>& player) const override;
    bool is_draw(const bgf::Player<int>& player) const override;

    std::unique_ptr<bgf::Board<int>> clone() const override;
    std::vector<bgf::Move<int>> get_valid_moves(int symbol) const override;
};

class NumericalMinimaxPlayer : public bgf::Player<int> {
private:
    int minimax(bgf::Board<int>& sim_board, int depth, bool is_maximizing, int alpha, int beta) const;

public:
    NumericalMinimaxPlayer(std::string name, int symbol);

    std::optional<bgf::Move<int>> choose_move() override;
};

class NumericalConsoleUI : public bgf::ConsoleUI<int> {
public:
    NumericalConsoleUI();

    std::array<std::shared_ptr<bgf::Player<int>>, 2> setup_players() override;
    std::optional<bgf::Move<int>> get_human_move(const bgf::Player<int>& player) override;
};
