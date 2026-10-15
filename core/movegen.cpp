#include "board.h"
#include "movegen.h"
#include <span>

namespace {

struct Dir {
	int df;	// file diff
	int dr;	// rank diff
};

constexpr Dir KNIGHT_DIRS[] = {
	{ 1, 2 }, { 2, 1 }, { 2, -1 }, { 1, -2 },
	{ -1, -2 }, { -2, -1 }, { -2, 1 }, { -1, 2 }
};

constexpr Dir KING_DIRS[] = {
	{ 1, 0 }, { 1, 1 }, { 0, 1 }, { -1, 1 },
	{ -1, 0 }, { -1, -1 }, { 0, -1 }, { 1, -1 }
};

constexpr Dir ROOK_DIRS[] = {
	{ 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 }
};

constexpr Dir BISHOP_DIRS[] = {
	{ 1, 1 }, { 1, -1 }, { -1, 1 }, { -1, -1 }
};

bool onBoard(int file, int rank) {
	return file >= 0 && file < 8 && rank >= 0 && rank < 8;
}

// for pieces that take a single step in each direction (knights & kings)
void addStepMoves(const Board& b, Square from,
	std::span<const Dir> dirs, std::vector<Move>& moves) {
	Colour friendly = b.sideToMove();

	for (const Dir& d : dirs) {
		int file = fileOf(from) + d.df;
		int rank = rankOf(from) + d.dr;
		if (!onBoard(file, rank)) {
			continue;					//skip if jumps off board
		}

		Square to = squareAt(rank, file);
		Piece target = b.pieceAt(to);	//can be empty

		if (target.isEmpty()) {
			moves.push_back({ from, to });	//nothing there, can move, nothing cpatured
		}
		else if (target.colour != friendly) {
			moves.push_back({ from, to, PieceType::None, MoveFlag::Capture });
		}
		//else, a friendly piece occupies the square: no move.
	}
}

//for pieces that slide until blocked
void addSlideMoves(const Board& b, Square from,
		std::span<const Dir> dirs, std::vector<Move>& moves) {
	Colour friendly = b.sideToMove();

	for (const Dir& d : dirs) {
		int file = fileOf(from) + d.df;
		int rank = rankOf(from) + d.dr;

		while (onBoard(file, rank)) {
			Square to = squareAt(rank, file);
			Piece target = b.pieceAt(to);

			if (target.isEmpty()) {				//if no piece in way
				moves.push_back({ from, to });	//add valid move and keep sliding
			}
			else {								//if piece is in way, friendly or opposing
				if (target.colour != friendly) {
					moves.push_back({ from, to, PieceType::None, MoveFlag::Capture });	//add capture if enemy piece
				}
				break;	//cannot move further.
			}

			file += d.df;	//slide on if was no piece in way
			rank += d.dr;
		}
	}
}

void addPawnMove(Square from, Square to, uint8_t flags,
	Colour friendly, std::vector<Move>& moves) {
	int lastRank = (friendly == Colour::White) ? 7 : 0;

	if (rankOf(to) == lastRank) {
		for (PieceType promo : {PieceType::Queen, PieceType::Rook, PieceType::Bishop, PieceType::Knight}) {
			moves.push_back({ from, to, promo, flags });
		}
	}
	else {
		moves.push_back({ from, to, PieceType::None, flags });
	}
}

void addPawnMoves(const Board& b, Square from, std::vector<Move>& moves) {
	Colour friendly = b.sideToMove();
	int forward = (friendly == Colour::White) ? 1 : -1;
	int startRank = (friendly == Colour::White) ? 1 : 6;
	int file = fileOf(from);
	int rank = rankOf(from);
	//add single push, then double if on start rank
	Square single = squareAt(rank + forward, file);
	if (b.pieceAt(single).isEmpty()) {
		addPawnMove(from, single, MoveFlag::None, friendly, moves);

		if (rank == startRank) {
			Square doubler = squareAt(rank + 2 * forward, file);
			if (b.pieceAt(doubler).isEmpty()) {
				addPawnMove(from, doubler, MoveFlag::DoublePush, friendly, moves);
			}
		}
	}
	//add diagonal captures including en passant
	for (int df : {-1, 1}) {
		int captureFile = file + df;
		if (!onBoard(captureFile, rank + forward)) {
			continue;
		}
		Square to = squareAt(rank + forward, captureFile);
		Piece target = b.pieceAt(to);

		if (!target.isEmpty() && target.colour != friendly) {
			addPawnMove(from, to, MoveFlag::Capture, friendly, moves);
		}
		else if (to == b.enPassantSquare()) {
			addPawnMove(from, to, MoveFlag::Capture | MoveFlag::EnPassant, friendly, moves);
		}
	}
}

Square findKing(const Board& b, Colour c) {
	for (Square sq = 0; sq < 64; ++sq) {
		Piece p = b.pieceAt(sq);
		if (p.type == PieceType::King && p.colour == c) {
			return sq;
		}
	}
	return -1;	//king not found
}

void addCastlingMoves(const Board& b, std::vector<Move>& moves) {
	Colour friendly = b.sideToMove();
	Colour enemy = opposite(friendly);
	int base = (friendly == Colour::White) ? 0 : 56;	//makes calcs work for black and white (rank 1 vs 8)

	uint8_t kingSide = (friendly == Colour::White) ? CastlingRight::WhiteKing : CastlingRight::BlackKing;
	uint8_t queenSide = (friendly == Colour::White) ? CastlingRight::WhiteQueen : CastlingRight::BlackQueen;


	Square b1 = base + 1, c1 = base + 2, d1 = base + 3, e1 = base + 4, f1 = base + 5, g1 = base + 6;

	if ((b.castling() & kingSide)
		&& b.pieceAt(f1).isEmpty() && b.pieceAt(g1).isEmpty()
		&& !isSquareAttacked(b, e1, enemy) && !isSquareAttacked(b, f1, enemy) && !isSquareAttacked(b, g1, enemy)) {
		moves.push_back({ e1, g1, PieceType::None, MoveFlag::Castle });
	}

	if ((b.castling() & queenSide)
		&& b.pieceAt(d1).isEmpty() && b.pieceAt(c1).isEmpty() && b.pieceAt(b1).isEmpty()
		&& !isSquareAttacked(b, e1, enemy) && !isSquareAttacked(b, d1, enemy) && !isSquareAttacked(b, c1, enemy)) {
		moves.push_back({ e1, c1, PieceType::None, MoveFlag::Castle });
	}
}

}	//namespace closed

//is Square sq attacked by Colour 'enemy'?
bool isSquareAttacked(const Board& b, Square sq, Colour enemy) {
	int file = fileOf(sq);
	int rank = rankOf(sq);

	//Is there a piece of 'type' belonging to enemy at (f,r)?
	auto hasAttacker = [&](int f, int r, PieceType type) {
		if (!onBoard(f, r)) {
			return false;
		}
		Piece p = b.pieceAt(squareAt(r, f));
		return p.type == type && p.colour == enemy;
		};

	//pawns attack diagonally forward, so check for pawn diagonally one rank 'behind' square
	int pawnRank = (enemy == Colour::White) ? rank - 1 : rank + 1;
	if (hasAttacker(file - 1, pawnRank, PieceType::Pawn)
		|| hasAttacker(file + 1, pawnRank, PieceType::Pawn)) {
		return true;
	}

	//knights and kings are a signle step away
	for (const Dir& d : KNIGHT_DIRS) {
		if (hasAttacker(file + d.df, rank + d.dr, PieceType::Knight)) {
			return true;
		}
	}
	for (const Dir& d : KING_DIRS) {
		if (hasAttacker(file + d.df, rank + d.dr, PieceType::King)) {
			return true;
		}
	}

	//for sliders, walk outward; the first piece hit decides
	auto slidingAttack = [&](std::span<const Dir> dirs, PieceType slider) {
		for (const Dir& d : dirs) {
			int f = file + d.df;
			int r = rank + d.dr;
			while (onBoard(f, r)) {
				Piece p = b.pieceAt(squareAt(r, f));
				if (!p.isEmpty()) {
					if (p.colour == enemy && (p.type == slider
										   || p.type == PieceType::Queen)) {
						return true;
					}
					break;	//if not empty and not attacker, attacks blocked in this dir. move to next
				}
				f += d.df;
				r += d.dr;	//if not, keep sliding
			}
		}
		return false;	//no sliding attacker found, return false
	};

	return slidingAttack(ROOK_DIRS, PieceType::Rook)		//final checks,
		|| slidingAttack(BISHOP_DIRS, PieceType::Bishop);	//false if not attacked here
}

bool isInCheck(const Board& b, Colour c) {
	return isSquareAttacked(b, findKing(b, c), opposite(c));
}

std::vector<Move> generatePseudoLegalMoves(const Board& b) {
	std::vector<Move> moves;
	moves.reserve(64);
	Colour friendly = b.sideToMove();

	for (Square from = 0; from < 64; ++from) {
		Piece p = b.pieceAt(from);
		if (p.isEmpty() || p.colour != friendly) {
			continue;
		}

		switch (p.type) {
			case PieceType::Knight:
				addStepMoves(b, from, KNIGHT_DIRS, moves);
				break;
			case PieceType::King:
				addStepMoves(b, from, KING_DIRS, moves);
				break;
			case PieceType::Bishop:
				addSlideMoves(b, from, BISHOP_DIRS, moves);
				break;
			case PieceType::Rook:
				addSlideMoves(b, from, ROOK_DIRS, moves);
				break;
			case PieceType::Queen:
				addSlideMoves(b, from, ROOK_DIRS, moves);
				addSlideMoves(b, from, BISHOP_DIRS, moves);
				break;
			case PieceType::Pawn:
				addPawnMoves(b, from, moves);
				break;
			default:
				break;
		}
	}
	addCastlingMoves(b, moves);
	return moves;
}

std::vector<Move> generateLegalMoves(Board& b) {
	std::vector<Move> legal;
	legal.reserve(64);
	Colour friendly = b.sideToMove();	//grab here so we check for correct side

	for (const Move& m : generatePseudoLegalMoves(b)) {
		b.makeMove(m);
		if (!isInCheck(b, friendly)) {
			legal.push_back(m);
		}
		b.unmakeMove();
	}
	return legal;
}

std::vector<Move> generateLegalCaptures(Board& b) {
	std::vector<Move> legal;
	Colour friendly = b.sideToMove();

	for (const Move& m : generatePseudoLegalMoves(b)) {
		if (!(m.flags & MoveFlag::Capture)) {
			continue;                              // skip quiet moves BEFORE the expensive legality check
		}
		b.makeMove(m);
		if (!isInCheck(b, friendly)) {
			legal.push_back(m);
		}
		b.unmakeMove();
	}
	return legal;
}

bool insufficientMaterial(const Board& b) {
	int minors = 0;           // knights and bishops, both sides
	int whiteBishopShade = -1, blackBishopShade = -1;

	for (Square sq = 0; sq < 64; ++sq) {
		Piece p = b.pieceAt(sq);
		switch (p.type) {
			case PieceType::Pawn:
			case PieceType::Rook:
			case PieceType::Queen:
				return false;                         // these can always force mate
			case PieceType::Knight:
				++minors;
				break;
			case PieceType::Bishop: {
				++minors;
				int shade = (rankOf(sq) + fileOf(sq)) % 2;   // light or dark square
				if (p.colour == Colour::White) whiteBishopShade = shade;
				else blackBishopShade = shade;
				break;
			}
			default:
				break;
		}
	}

	if (minors <= 1) return true;                     // K v K, K+N v K, K+B v K

	// K+B v K+B with both bishops on the same shade of square
	return minors == 2 && whiteBishopShade != -1 && whiteBishopShade == blackBishopShade;
}