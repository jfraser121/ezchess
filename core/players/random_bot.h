#pragma once
#include<random>
#include "player.h"

class RandomBot : public Player {
public:
	std::optional<Move> chooseMove(const Board& board) override;
	std::string name() const override { return "RandomBot"; }
private:
	std::mt19937 rng{ std::random_device{}() };
};