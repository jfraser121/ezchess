#include <cassert>
#include <iostream>
#include <string>
#include <vector>
#include "board.h"
#include "movegen.h"
#include "notation.h"

// ---------- Helpers ----------

// Checks the number of pseudo-legal moves for a position
void expectMoveCount(const std::string& fen, size_t expected) {
    Board b(fen);
    size_t actual = generatePseudoLegalMoves(b).size();

    if (actual != expected) {
        std::cout << "FAIL (pseudo-legal): " << fen << '\n'
            << "  expected " << expected << ", got " << actual << '\n'
            << b << '\n';
    }
    assert(actual == expected);
}

// Checks the number of legal moves for a position
void expectLegalCount(const std::string& fen, size_t expected) {
    Board b(fen);
    size_t actual = generateLegalMoves(b).size();

    if (actual != expected) {
        std::cout << "FAIL (legal): " << fen << '\n'
            << "  expected " << expected << ", got " << actual << '\n'
            << b << '\n';
    }
    assert(actual == expected);
}

// Is there a move from 'from' to 'to' in the list?
bool hasMove(const std::vector<Move>& moves, Square from, Square to) {
    for (const Move& m : moves) {
        if (m.from == from && m.to == to) {
            return true;
        }
    }
    return false;
}

// ---------- Tests ----------

void testKnightsAndKings() {
    expectMoveCount("4k3/8/8/8/3N4/8/8/4K3 w - - 0 1", 13);    // knight d4 (8) + king e1 (5)
    expectMoveCount("4k3/8/8/8/8/8/8/N3K3 w - - 0 1", 7);      // knight a1 (2) + king e1 (5)
}

void testSliders() {
    expectMoveCount("4k3/8/8/8/3R4/8/8/4K3 w - - 0 1", 19);    // rook d4 (14) + king (5)
    expectMoveCount("4k3/8/8/8/3B4/8/8/4K3 w - - 0 1", 18);    // bishop d4 (13) + king (5)
    expectMoveCount("4k3/8/8/8/3Q4/8/8/4K3 w - - 0 1", 32);    // queen d4 (27) + king (5)
    expectMoveCount("4k3/8/3p4/8/3R4/8/8/4K3 w - - 0 1", 17);  // rook blocked by d6 pawn (12) + king (5)
}

void testPawns() {
    expectMoveCount(Board::START_FEN, 20);                       // 16 pawn + 4 knight
    expectMoveCount("4k3/8/8/8/4p3/8/4P3/4K3 w - - 0 1", 5);     // e2 pawn: e3 only (e4 blocked) + king 4
    expectMoveCount("4k3/8/8/8/8/4p3/4P3/4K3 w - - 0 1", 4);     // e2 pawn fully blocked + king 4
    expectMoveCount("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 1", 7);     // e6 push + en passant d6 + king 5
    expectMoveCount("4k3/P7/8/8/8/8/8/4K3 w - - 0 1", 9);        // a7-a8: 4 promotions + king 5
    expectMoveCount("1n2k3/P7/8/8/8/8/8/4K3 w - - 0 1", 13);     // 4 push promotions + 4 capture promotions + king 5
    expectMoveCount("4k3/4p3/8/8/8/8/8/4K3 b - - 0 1", 6);       // black e7: e6, e5 + black king 4
}

void testAttacks() {
    Board rook("4k3/8/8/8/3r4/8/8/4K3 w - - 0 1");
    assert(isSquareAttacked(rook, parseSq("d1"), Colour::Black));      // down the d-file
    assert(!isSquareAttacked(rook, parseSq("e1"), Colour::Black));     // different file

    Board knight("4k3/8/8/8/8/5n2/8/4K3 w - - 0 1");
    assert(isSquareAttacked(knight, parseSq("e1"), Colour::Black));    // knight f3 hits e1

    Board blackPawn("4k3/8/8/8/8/8/3p4/4K3 w - - 0 1");
    assert(isSquareAttacked(blackPawn, parseSq("e1"), Colour::Black)); // black pawns attack downwards

    Board whitePawn("4k3/8/8/8/8/8/3P4/4K3 b - - 0 1");
    assert(isSquareAttacked(whitePawn, parseSq("e3"), Colour::White)); // white pawns attack upwards
    assert(!isSquareAttacked(whitePawn, parseSq("e1"), Colour::White));
}

void testCastling() {
    expectMoveCount("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1", 26);   // includes both castles
    expectMoveCount("r3k2r/8/8/8/8/8/8/R3K2R w - - 0 1", 24);      // no rights: no castles

    Board fAttacked("4kr2/8/8/8/8/8/8/R3K2R w KQ - 0 1");          // black rook attacks f1
    std::vector<Move> moves = generatePseudoLegalMoves(fAttacked);
    assert(!hasMove(moves, parseSq("e1"), parseSq("g1")));         // can't pass through f1
    assert(hasMove(moves, parseSq("e1"), parseSq("c1")));          // queenside still fine

    Board bAttacked("1r2k3/8/8/8/8/8/8/R3K2R w KQ - 0 1");         // black rook attacks b1
    std::vector<Move> moves2 = generatePseudoLegalMoves(bAttacked);
    assert(hasMove(moves2, parseSq("e1"), parseSq("c1")));         // b1 attacked is allowed
}

void testLegality() {
    expectLegalCount(Board::START_FEN, 20);
    expectLegalCount("4k3/4r3/8/8/8/8/4N3/4K3 w - - 0 1", 4);     // pinned knight can't move; king has 4
    expectLegalCount("4k3/8/8/8/8/8/8/r3K3 w - - 0 1", 3);        // in check: only d2, e2, f2 escape
    expectLegalCount("4k3/8/8/8/8/8/5PPP/r5K1 w - - 0 1", 0);     // back-rank checkmate
}

//---- notation tests ---
void testNotation() {
    Board b;
    assert(findMove(b, "e2e4").has_value());     // legal
    assert(!findMove(b, "e2e5").has_value());    // pawns can't move three squares
    assert(!findMove(b, "hello").has_value());   // rubbish input

    Board castle("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
    std::optional<Move> m = findMove(castle, "e1g1");
    assert(m && (m->flags & MoveFlag::Castle));  // castling flag set automatically
}

//---- checks tests ---

// ---- draw rule tests ----
void testDraws() {
    assert(insufficientMaterial(Board("4k3/8/8/8/8/8/8/4K3 w - - 0 1")));      // K v K
    assert(insufficientMaterial(Board("4k3/8/8/8/8/8/8/2B1K3 w - - 0 1")));    // K+B v K
    assert(!insufficientMaterial(Board("4k3/8/8/8/8/8/8/R3K3 w - - 0 1")));    // K+R v K can mate
    assert(!insufficientMaterial(Board(Board::START_FEN)));
}

// ---------- Run everything ----------

int main() {
    testKnightsAndKings();
    testSliders();
    testPawns();
    testAttacks();
    testCastling();
    testLegality();
    testDraws();
    testNotation();
}