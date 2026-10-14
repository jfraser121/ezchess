#include "eval.h"

int evaluate(const Board& b) {
	int score = 0;
	Colour friendly = b.sideToMove();
	for (Square sq = 0; sq < 64; ++sq) {
		Piece p = b.pieceAt(sq);
		int value = pieceValue(p.type);
		score += (p.colour == friendly) ? value : -value;
	}
	return score;
}