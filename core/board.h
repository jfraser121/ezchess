#pragma once
#include <string>
#include <array>
#include <vector>
#include <ostream> 
#include "types.h"

namespace CastlingRight {
	constexpr uint8_t WhiteKing = 1 << 0;	// K 0001
	constexpr uint8_t WhiteQueen = 1 << 1;	// Q 0010
	constexpr uint8_t BlackKing = 1 << 2;	// k 0100
	constexpr uint8_t BlackQueen = 1 << 3;	// q 1000
}

class Board {
public:
	static constexpr const char* START_FEN =
		"rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";

	Board();									//default starting board (call other constructor)
	explicit Board(const std::string& fen);		//any board u like from a FEN

	//Setup
	void loadFEN(const std::string& fen);

	//Debug (early vis)
	std::string toString() const;

	//Queries
	Piece pieceAt(Square sq) const;
	Colour sideToMove() const { return side; }
	Square enPassantSquare() const { return enPassant; }
	uint8_t castling() const { return castlingRights; }
	int halfmoves() const { return halfmoveClock; }

	//Changing the postition
	void makeMove(const Move& m);
	void unmakeMove();	//pops top move from 'Undo' stack

private:
	void clear();
	void parsePlacement(const std::string& s);
	void parseSideToMove(const std::string& s);
	void parseCastling(const std::string& s);
	void parseEnPassant(const std::string& s);
	static uint8_t rightsLostAt(Square sq);
private:
	std::array<Piece, 64> squares{};
	Colour side = Colour::White;
	uint8_t castlingRights = 0;	// 4 bits: white kingside, white queenside, black kingside, black queenside
	Square enPassant = -1;		// -1 means none, otherwise is the enPassant square (0-63)
	int halfmoveClock = 0;
	int fullmoveNumber = 1;

	struct Undo {
		Move move;
		Piece captured;
		uint8_t castlingRights;
		Square enPassant;
		int halfmoveClock;
	};
	std::vector<Undo> history;
};

std::ostream& operator<<(std::ostream& os, const Board& b);