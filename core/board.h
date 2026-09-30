#pragma once
#include <memory>
#include <string>
#include <array>
#include <vector>
#include "types.h"
#include "pieces/chessmen.h"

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
	const Chessman* pieceAt(Square sq) const;
	Colour sideToMove() const { return side; }
	bool isSquareAttacked(Square sq, Colour by) const;
	bool inCheck(Colour c) const;

	//Changing the postition
	void makeMove(const Move& m);
	void unmakeMove(const Move& m);

private:
	std::array<std::unique_ptr<Chessman>, 64> squares;
	Colour side = Colour::White;
	uint8_t castlingRights = 0;	// 4 bits: white kingside, white queenside, black kingside, black queenside
	Square enPassant = -1;		// -1 means none, otherwise .... ?
	int halfmoveClock = 0;
	int fullmoveNumber = 1;

	struct Undo {
		std::unique_ptr<Chessman> captured;
		uint8_t castlingRights;
		Square enpassant;
		int halfmoveClock;
	};
	std::vector<Undo> history;
};