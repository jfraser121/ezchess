#pragma once
#include <random>
#include "player.h"

class GreedyBot : public Player {
public:
    GreedyBot() = default;  //check random_bot for different init style
    explicit GreedyBot(std::string name) : playerName(std::move(name)) {}

    std::optional<Move> chooseMove(const Board& board) override;
    std::string name() const override { return playerName; }

private:
    std::string playerName = "GreedyBot";
    std::mt19937 rng{ std::random_device{}() };
};