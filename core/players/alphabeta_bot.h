#pragma once
#include "player.h"

class AlphaBetaBot : public Player {
public:
	explicit AlphaBetaBot(int depth = 4) : depth(depth) {}

	std::optional<Move> chooseMove(const Board& board) override;
	std::string name() const override { return "alphaBetaBot"; }
	SearchInfo lastSearchInfo() const override { return info; }
private:
	int negamax(Board& b, int depth, int alpha, int beta, int ply);
	int quiescence(Board& b, int alpha, int beta);

	int depth;
	SearchInfo info;
};