#pragma once
#include <cstdint>
#include <cctype>
#include <string_view>
#include <string>

using Square = int; //refer to squares as sqaures. 0-63: a1=0, h1=7, a2=8

constexpr Square squareAt(int rank, int file) {
	return rank * 8 + file;
}

constexpr int rankOf(Square sq) { return sq / 8; }	//0-7
constexpr int fileOf(Square sq) { return sq % 8; }	//0-7

constexpr Square parseSq(std::string_view s) {
	return squareAt(s[1] - '1', s[0] - 'a');
}

inline std::string sqToString(Square s) {
	return { static_cast<char>('a' + fileOf(s)), static_cast<char>('1' + rankOf(s)) };
}


enum class Colour : uint8_t { White, Black };

constexpr Colour opposite(Colour c) {
	return c == Colour::White ? Colour::Black : Colour::White;
}

enum class PieceType : uint8_t { None, Pawn, Knight, Bishop, Rook, Queen, King};

struct Piece {
	PieceType type = PieceType::None;
	Colour colour = Colour::White;

	bool isEmpty() const { return type == PieceType::None; }
	bool operator==(const Piece& o) const {
		if (isEmpty() || o.isEmpty()) {
			return isEmpty() && o.isEmpty();
		}
		return type == o.type && colour == o.colour;
	}
};

inline char toChar(Piece p) {
	constexpr const char* chars = ".PNBRQK";	//indexed by PieceType. needs PT to stay in same order!!
	char c = chars[static_cast<uint8_t>(p.type)];
	if (p.colour == Colour::Black && !p.isEmpty()) {
		c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
	}
	return c;
}
static_assert(static_cast<int>(PieceType::King) == 6, "toChar's lookup string assumes PieceType's order");

inline PieceType pieceTypeFromChar(char c) {
	switch (std::tolower(static_cast<unsigned char>(c))) {
		case 'p': return PieceType::Pawn;
		case 'n': return PieceType::Knight;
		case 'b': return PieceType::Bishop;
		case 'r': return PieceType::Rook;
		case 'q': return PieceType::Queen;
		case 'k': return PieceType::King;
		default:  return PieceType::None;
	}
}

namespace MoveFlag {
	constexpr uint8_t None = 0;				//0000
	constexpr uint8_t Capture = 1 << 0;		//0001
	constexpr uint8_t EnPassant = 1 << 1;	//0010
	constexpr uint8_t Castle = 1 << 2;		//0100
	constexpr uint8_t DoublePush = 1 << 3;	//1000
}

struct Move {
	Square from = 0;
	Square to = 0;
	PieceType promotion = PieceType::None;		// will a promotion take place on this move? if so, to what?
	uint8_t flags = 0;					// will castling take place? or en passant?

	bool operator==(const Move&) const = default;
};
