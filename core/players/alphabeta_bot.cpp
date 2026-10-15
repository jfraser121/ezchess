#include <algorithm>
#include "alphabeta_bot.h"
#include "engine/eval.h"
#include "movegen.h"

namespace {
constexpr int INF = 1'000'000;
constexpr int MATE = 100'000;

// A quick guess at how promising a move is (higher = try it sooner)
int scoreMove(const Board& b, const Move& m) {
	int score = 0;

	if (m.flags & MoveFlag::Capture) {
		// En passant captures a pawn that isn't on the 'to' square
		PieceType victim = (m.flags & MoveFlag::EnPassant) ? PieceType::Pawn
			: b.pieceAt(m.to).type;
		PieceType attacker = b.pieceAt(m.from).type;

		// MVV-LVA: a big victim matters most; a cheap attacker breaks ties
		score += 10'000 + 10 * pieceValue(victim) - pieceValue(attacker);
	}

	if (m.promotion != PieceType::None) {
		score += 9'000 + pieceValue(m.promotion);
	}

	return score;
}

void orderMoves(const Board& b, std::vector<Move>& moves) {
	std::sort(moves.begin(), moves.end(),
		[&](const Move& x, const Move& y) {
			return scoreMove(b, x) > scoreMove(b, y);
		});
}
}

// Keeps following captures until the position is quiet, then evaluates
int AlphaBetaBot::quiescence(Board& b, int alpha, int beta) {
	++info.nodes;

	int standPat = evaluate(b);					// the score if we stop capturing here
	if (standPat >= beta) {
		return beta;
	}
	if (standPat > alpha) {
		alpha = standPat;
	}

	std::vector<Move> moves = generateLegalCaptures(b);
	orderMoves(b, moves);

	for (const Move& m : moves) {
		b.makeMove(m);
		int score = -quiescence(b, -beta, -alpha);
		b.unmakeMove();

		if (score >= beta) {
			return beta;
		}
		if (score > alpha) {
			alpha = score;
		}
	}
	return alpha;
}

// Searches 'depth' moves ahead, then hands over to quiescence
int AlphaBetaBot::negamax(Board& b, int depth, int alpha, int beta, int ply) {
	++info.nodes;

	std::vector<Move> moves = generateLegalMoves(b);
	if (moves.empty()) {
		// Checkmate: the worst result, but prefer being mated later (and mating sooner)
		return isInCheck(b, b.sideToMove()) ? -MATE + ply : 0;   // 0 = stalemate draw
	}
	if (depth == 0) {
		return quiescence(b, alpha, beta);
	}

	orderMoves(b, moves);
	for (const Move& m : moves) {
		b.makeMove(m);
		int score = -negamax(b, depth - 1, -beta, -alpha, ply + 1);	//alpha & beta get swapped and negated
		b.unmakeMove();

		if (score >= beta) {
			return beta;
		}
		if (score > alpha) {
			alpha = score;
		}
	}
	return alpha;
}

std::optional<Move> AlphaBetaBot::chooseMove(const Board& board) {
	info = SearchInfo{};
	info.depth = depth;

	Board b = board;
	std::vector<Move> moves = generateLegalMoves(b);
	if (moves.empty()) {
		return std::nullopt;
	}

	Move best = moves[0];
	int alpha = -INF;

	for (const Move& m : moves) {
		b.makeMove(m);
		int score = -negamax(b, depth - 1, -INF, -alpha, 1);
		b.unmakeMove();

		if (score > alpha) {
			alpha = score;
			best = m;
		}
	}

	info.score = alpha;
	return best;
}