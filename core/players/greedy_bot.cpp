#include "greedy_bot.h"
#include "engine/eval.h"
#include "movegen.h"

std::optional<Move> GreedyBot::chooseMove(const Board& board) {
	Board b = board;
	std::vector<Move> moves = generateLegalMoves(b);
	if (moves.empty()) {
		return std::nullopt;
	}

	int bestScore = -1'000'000;
	std::vector<Move> bestMoves;

	for (const Move& m : moves) {
		b.makeMove(m);
		int score;
		if (generateLegalMoves(b).empty()) {
			score = isInCheck(b, b.sideToMove()) ? 1'000'000 : 0;   // checkmate: best possible; stalemate: a draw
		}
		else {
			score = -evaluate(b); 	//eval gives from stm's pov (currently opponent)
		}
		b.unmakeMove();

		if (score > bestScore) {
			bestScore = score;
			bestMoves = { m };
		}
		else if (score == bestScore) {
			bestMoves.push_back(m);
		}
	}

	info.depth = 1;
	info.score = bestScore;
	info.nodes = moves.size();

	std::uniform_int_distribution<size_t> pick(0, bestMoves.size() - 1);
	return bestMoves[pick(rng)];
}