#include "board.h"
#include <sstream>
#include <cctype>
#include <format>

Board::Board() : Board(START_FEN) {}

Board::Board(const std::string& fen) {
	loadFEN(fen);
}

// FEN parsing functions
// eg fen: "rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1";
void Board::loadFEN(const std::string& fen) {
	clear();

	std::istringstream ss(fen);
	std::string placement, sideStr, castling, ep;
	ss >> placement >> sideStr >> castling >> ep >> halfmoveClock >> fullmoveNumber;

	parsePlacement(placement);
	parseSideToMove(sideStr);
	parseCastling(castling);
	parseEnPassant(ep);
}

void Board::parsePlacement(const std::string& s) {
	//	gets rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR  
	// (for example)
	int rank = 7;	//fen starts on rank 8 (0-7 internally)
	int file = 0;	//start on file a

	for (char c : s) {
		if (c == '/') {
			--rank;
			file = 0;
		}
		else if (c >= '1' && c <= '8') {
			file += c - '0';	//skip that many squares (initted as empty)
		}
		else {
			Colour colour = std::isupper(static_cast<unsigned char>(c))
				? Colour::White : Colour::Black;	//upper case for white
			squares[rank * 8 + file] = Piece{ pieceTypeFromChar(c), colour };
			++file;
		}
	}

}
void Board::parseSideToMove(const std::string& s) {
	side = (s == "b") ? Colour::Black : Colour::White;
}
void Board::parseCastling(const std::string& s) {
	castlingRights = 0;
	for (char c : s) {
		switch (c) {
			case 'K': castlingRights |= CastlingRight::WhiteKing; break;
			case 'Q': castlingRights |= CastlingRight::WhiteQueen; break;
			case 'k': castlingRights |= CastlingRight::BlackKing; break;
			case 'q': castlingRights |= CastlingRight::BlackQueen; break;
			default: break;
		}
	}
}
void Board::parseEnPassant(const std::string& s) {
	if (s == "-") {
		enPassant = -1;
		return;
	}
	int file = s[0] - 'a';
	int rank = s[1] - '1';
	enPassant = rank * 8 + file;
}

void Board::clear() {
	squares.fill({});
	side = Colour::White;
	castlingRights = 0;
	enPassant = -1;
	halfmoveClock = 0;
	fullmoveNumber = 1;
	history.clear();
}

std::string Board::toString() const {
	std::string s;

	for (int rank = 7; rank >= 0; rank--) {
		s += std::to_string(rank + 1);	//print rank num
		s += "  ";
		for (int file = 0; file < 8; ++file) {
			s += toChar(squares[rank * 8 + file]);
			s += ' ';
		}
		s += '\n';
	}
	s += "\n   a b c d e f g h\n";

	s += std::format("Side: {}  Castling: {:04b}  EP: {}\n",
		side == Colour::White ? "w" : "b", castlingRights, enPassant);
	return s;
}

Piece Board::pieceAt(Square sq) const {
	return squares[sq];
}

void Board::makeMove(const Move& m) {
	Piece moving = squares[m.from];

	// 1. save what we would need to undo this move
	Undo u;
	u.move = m;
	u.captured = squares[m.to]; //maybe None, maybe a piece
	u.castlingRights = castlingRights; //what were they like?
	u.enPassant = enPassant;
	u.halfmoveClock = halfmoveClock;

	// 2. En passant: the captured pawn isn't on the 'to square,
		// ... it is behind it!
	if (m.flags & MoveFlag::EnPassant) {
		Square capSq = (side == Colour::White) ? m.to - 8 : m.to + 8;
		u.captured = squares[capSq]; //update record to be correct for special case
		squares[capSq] = Piece{};	//empty the square
	}

	// 3. move the piece
	squares[m.to] = moving;
	squares[m.from] = Piece{};	// REPLACE WITH EMPTY_SQUARE SOON!

	// 4. Promotion? replace pawn with new piece
	if (m.promotion != PieceType::None) {
		squares[m.to] = Piece{ m.promotion, side };
	}

	// 5. Castling. Move the rook as well!
	if (m.flags & MoveFlag::Castle) {
		if (m.to == m.from + 2) {	// kingside
			squares[m.from + 1] = squares[m.from + 3];
			squares[m.from + 3] = Piece{};
		}
		else {						// queenside
			squares[m.from - 1] = squares[m.from - 4];
			squares[m.from - 4] = Piece{};
		}
	}

	// 6. Set en passant square: 
	enPassant = -1;
	if (m.flags & MoveFlag::DoublePush) {
		enPassant = (m.from + m.to) / 2;	// the square the pawn skipped over
	}

	// 7. Castling rights lost if king or rook moves, or rook is captured
	castlingRights &= ~rightsLostAt(m.from);	//king or rook moved?
	castlingRights &= ~rightsLostAt(m.to);		//rook captured?

	// 8. Clocks
	if (moving.type == PieceType::Pawn || !u.captured.isEmpty()) {
		halfmoveClock = 0;	//pawn move or capture resets hmClock
	}
	else {
		++halfmoveClock;
	}
	if (side == Colour::Black) {
		++fullmoveNumber;
	}

	// 9. Switch sides and record undo info
	side = opposite(side);
	history.push_back(u);
}

void Board::unmakeMove() {
	// 1. retrieve saved info for move
	Undo u = history.back();
	history.pop_back();
	const Move& m = u.move;

	// 2. flip to correct side & deal with moveNum
	side = opposite(side);
	if (side == Colour::Black) {
		--fullmoveNumber;
	}

	// 3. Restore the state stored in Undo
	castlingRights = u.castlingRights;
	enPassant = u.enPassant;
	halfmoveClock = u.halfmoveClock;

	// 4. Move piece back, unpromote pawns
	Piece moved = squares[m.to];
	if (m.promotion != PieceType::None) {
		moved = Piece{ PieceType::Pawn, side };
	}
	squares[m.from] = moved;

	// 5. replace whatever was on square moved to, and enPassanted pawns
	if (m.flags & MoveFlag::EnPassant) {
		squares[m.to] = Piece{};
		Square capSq = (side == Colour::White) ? m.to - 8 : m.to + 8;
		squares[capSq] = u.captured;
	}
	else {
		squares[m.to] = u.captured;
	}

	// 6. return castled rooks
	if (m.flags & MoveFlag::Castle) {
		if (m.to == m.from + 2) {
			squares[m.from + 3] = squares[m.from + 1];
			squares[m.from + 1] = Piece{};
		}
		else {
			squares[m.from - 4] = squares[m.from - 1];
			squares[m.from - 1] = Piece{};
		}
	}
}

uint8_t Board::rightsLostAt(Square sq) {	//called for pieces moving to and from
	switch (sq) {	// checks if sq is one of the special squares that affect castling rights
		case 4:  return CastlingRight::WhiteKing | CastlingRight::WhiteQueen;
		case 0:  return CastlingRight::WhiteQueen;
		case 7:  return CastlingRight::WhiteKing;
		case 60: return CastlingRight::BlackKing | CastlingRight::BlackQueen;
		case 56: return CastlingRight::BlackQueen;
		case 63: return CastlingRight::BlackKing;
		default: return 0;
	}
}

std::ostream& operator<<(std::ostream& os, const Board& b) {
	return os << b.toString();
}