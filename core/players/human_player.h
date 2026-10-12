#pragma once
#include "player.h"

class HumanPlayer : public Player {
public:
    explicit HumanPlayer(std::string name = "You") : playerName(std::move(name)) {}

    std::optional<Move> chooseMove(const Board& board) override;
    std::string name() const override { return playerName; }

private:
    std::string playerName;
};