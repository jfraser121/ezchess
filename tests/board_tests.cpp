#include <cassert>
#include <iostream>
#include "board.h"

void testCastlingRoundTrip() {
    Board b("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
    std::string before = b.toString();
    b.makeMove({ 4, 6, PieceType::None, MoveFlag::Castle });
    b.unmakeMove();
    assert(b.toString() == before);
}

void testFenFields() {
    Board b("r3k2r/8/8/8/4P3/8/8/R3K2R b KQkq e3 0 1");
    assert(b.sideToMove() == Colour::Black);
    assert(b.enPassantSquare() == 20);
}

int main() {
    testCastlingRoundTrip();
    testFenFields();
    std::cout << "All board tests passed\n";
}