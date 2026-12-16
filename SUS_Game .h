#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <string>
#include <vector>

class SUSBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    int score_s = 0;
    int score_u = 0;

    int count_sus_through(int x, int y) const;
    int& score_ref(char symbol);
    bool board_full() const;

public:
    SUSBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool undo_move(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_lose(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;

    int get_score(char symbol) const;
};
class SUSAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol;

    int evaluate(const bgf::Board<char>& board) const;

    int minimax(
        const bgf::Board<char>& board,
        int depth,
        bool maximizing,
        int alpha,
        int beta
    ) const;

public:
    SUSAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
class SUSConsoleUI : public bgf::ConsoleUI<char> {
private:
    bgf::PlayerType prompt_type_no_ai(const std::string& label);

public:
    SUSConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
