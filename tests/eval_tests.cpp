#include <cassert>
#include <iostream>
#include "board.h"
#include "engine/eval.h"

void testEval() {
    assert(evaluate(Board(Board::START_FEN)) == 0);                       // equal material
    assert(evaluate(Board("4k3/8/8/8/8/8/8/3QK3 w - - 0 1")) == 900);    // White to move, White up a queen
    assert(evaluate(Board("4k3/8/8/8/8/8/8/3QK3 b - - 0 1")) == -900);   // Black to move, Black down a queen
    assert(evaluate(Board("r3k3/8/8/8/8/8/8/4K3 w - - 0 1")) == -500);   // White to move, White down a rook
}