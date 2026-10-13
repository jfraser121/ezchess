#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include "board.h"
#include "movegen.h"
#include "notation.h"

// Counts every position reachable in exactly 'depth' moves
uint64_t perft(Board& b, int depth) {
	if (depth == 0) {
		return 1;
	}
	uint64_t count = 0;
	for (const Move& m : generateLegalMoves(b)) {
		b.makeMove(m);
		count += perft(b, depth - 1);
		b.unmakeMove();
	}
	return count;
}

// Like perft, but prints the count under each first move (for debugging mismatches)
void divide(const std::string& fen, int depth) {
	Board b(fen);
	uint64_t total = 0;
	for (const Move& m : generateLegalMoves(b)) {
		b.makeMove(m);
		uint64_t n = perft(b, depth - 1);
		b.unmakeMove();
		std::cout << moveToString(m) << ": " << n << '\n';
		total += n;
	}
	std::cout << "Total: " << total << '\n';
}

// Runs perft on one position and compares against the known answer
bool check(const std::string& name, const std::string& fen, 
							int depth, uint64_t expected) {
	Board b(fen);
	auto start = std::chrono::steady_clock::now();
	uint64_t actual = perft(b, depth);
	auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
		std::chrono::steady_clock::now() - start).count();

	bool ok = (actual == expected);
	std::cout << (ok ? "PASS " : "FAIL ") << name << " depth " << depth
		<< ": " << actual << " (expected " << expected << ") in " << ms << " ms\n";
	return ok;
}


int main() {
	const std::string kiwipete = "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1";
	const std::string pos3 = "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1";
	const std::string pos4 = "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1";
	const std::string pos5 = "rnbq1k1r/pp1Pbppp/2p5/8/2B5/8/PPP1NnPP/RNBQK2R w KQ - 1 8";

	bool allOk = true;

	allOk &= check("start", Board::START_FEN, 1, 20);
	allOk &= check("start", Board::START_FEN, 2, 400);
	allOk &= check("start", Board::START_FEN, 3, 8902);
	allOk &= check("start", Board::START_FEN, 4, 197281);

	allOk &= check("kiwipete", kiwipete, 1, 48);
	allOk &= check("kiwipete", kiwipete, 2, 2039);
	allOk &= check("kiwipete", kiwipete, 3, 97862);

	allOk &= check("pos3", pos3, 1, 14);
	allOk &= check("pos3", pos3, 2, 191);
	allOk &= check("pos3", pos3, 3, 2812);
	allOk &= check("pos3", pos3, 4, 43238);

	allOk &= check("pos4", pos4, 1, 6);
	allOk &= check("pos4", pos4, 2, 264);
	allOk &= check("pos4", pos4, 3, 9467);

	allOk &= check("pos5", pos5, 1, 44);
	allOk &= check("pos5", pos5, 2, 1486);
	allOk &= check("pos5", pos5, 3, 62379);

	allOk &= check("start", Board::START_FEN, 5, 4865609);
	allOk &= check("kiwipete", kiwipete, 4, 4085603);
	allOk &= check("pos3", pos3, 5, 674624);
	allOk &= check("pos4", pos4, 4, 422333);
	allOk &= check("pos5", pos5, 4, 2103487);

	std::cout << (allOk ? "\nAll perft tests passed\n" : "\nSome perft tests FAILED\n");
}