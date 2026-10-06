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



std::ostream& operator<<(std::ostream& os, const Board& b) {
	return os << b.toString();
}