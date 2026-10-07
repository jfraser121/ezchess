#include "board.h"
#include <iostream>
#include <cassert>


int main() {
	//a test main. works! :)
	//Board start;
	//std::cout << start << '\n';
	//Move m{ 5, 27 };
	//start.makeMove(m);
	//std::cout << start << '\n';


	Board b("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
	std::string before = b.toString();

	Move castle{ 4, 6, PieceType::None, MoveFlag::Castle };   // e1 → g1
	b.makeMove(castle);
	std::cout << b;                         // king g1, rook f1, White's castling bits cleared
	b.unmakeMove(castle);
	std::string after = b.toString();

	//if (after != before) {
	std::cout << "BEFORE:\n" << before << "\nAFTER:\n" << after;
	//}

	//assert(after == before);         // everything restored exactly


	Board tricky{ "r3k2r/8/8/8/4P3/8/8/R3K2R b KQkq e3 0 1" };
	std::cout << tricky << '\n';
}