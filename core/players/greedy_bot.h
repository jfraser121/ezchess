#pragma once
#include <random>
#include "player.h"

class GreedyBot : public Player {
public:
    std::optional<Move> chooseMove(const Board& board) override;
    std::string name() const override { return "GreedyBot"; }
    SearchInfo lastSearchInfo() const override { return info; }

private:
    std::mt19937 rng{ std::random_device{}() };
    SearchInfo info;
};