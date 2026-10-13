#pragma once
#include<random>
#include "player.h"

class RandomBot : public Player {
public:
	explicit RandomBot(std::string name = "RandomBot") : playerName(std::move(name)) {}
	std::optional<Move> chooseMove(const Board& board) override;
	std::string name() const override { return playerName; }
private:
	std::mt19937 rng{ std::random_device{}() };
	std::string playerName;
};