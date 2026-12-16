#pragma once

#include "BoardGame_Framework.h"
#include <array>
#include <memory>
#include <optional>
#include <random>
#include <string>
#include <vector>

class ObstaclesBoard : public bgf::Board<char> {
private:
    static constexpr char BLANK = ' ';
    static constexpr char OBSTACLE = '#';
    std::mt19937 rng{ std::random_device{}() };

    bool has_four(char symbol) const;
    int count_empty() const;
    void add_obstacles(int amount);

public:
    ObstaclesBoard();

    bool update_board(const bgf::Move<char>& move) override;
    bool is_win(const bgf::Player<char>& player) const override;
    bool is_draw(const bgf::Player<char>& player) const override;

    std::unique_ptr<bgf::Board<char>> clone() const override;
    std::vector<bgf::Move<char>> get_valid_moves(char symbol) const override;
};
class ObstaclesAIPlayer : public bgf::Player<char> {
private:
    char opponent_symbol;

    int evaluate(const bgf::Board<char>& board) const;

    int minimax(
        const bgf::Board<char>& board,
        int depth,
        bool maximizing
    ) const;

public:
    ObstaclesAIPlayer(std::string name, char symbol);

    std::optional<bgf::Move<char>> choose_move() override;
};
class ObstaclesConsoleUI : public bgf::ConsoleUI<char> {
private:
    bgf::PlayerType prompt_type_no_ai(const std::string& label);

public:
    ObstaclesConsoleUI();

    std::array<std::shared_ptr<bgf::Player<char>>, 2> setup_players() override;
    std::optional<bgf::Move<char>> get_human_move(const bgf::Player<char>& player) override;
};
