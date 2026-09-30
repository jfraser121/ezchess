#pragma once
#include <cstdint>

using Square = int; //refer to squares as sqaures. 0-63: a1=0, h1=7, a2=8

enum class Colour : uint8_t { White, Black };

enum class Piece : uint8_t {
	None,						//empty square
	WP, WN, WB, WR, WQ, WK,		//white pieces
	BP, BN, BB, BR, BQ, BK		//black pieces
};

struct Move {
	Square from = 0;
	Square to = 0;
	Piece promotion = Piece::None;		// what a pawn becomes, if promoting
	uint8_t flags 0;					// capture, en passant, castling, double push
};