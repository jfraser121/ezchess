#include "board.h"
#include "movegen.h"
#include <iostream>
#include <cassert>

void printMoves(const std::vector<Move>& moves) {
    for (const Move& m : moves) {
        std::cout << sqToString(m.from) << sqToString(m.to) << ' ';
    }
    std::cout << "\n(" << moves.size() << " moves)\n\n";
}

void printBoard(const Board& b) {
    std::cout << b << "\n";
}


int main() {
	std::cout << "hi" << '\n';

    Board start;
    printBoard(start);
    printMoves(generatePseudoLegalMoves(start));

    Board centre("4k3/8/8/8/3N4/8/8/4K3 w - - 0 1");
    printBoard(centre);
    printMoves(generatePseudoLegalMoves(centre));

    Board corner("4k3/8/8/8/8/8/8/N3K3 w - - 0 1");
    printBoard(corner);
    printMoves(generatePseudoLegalMoves(corner));

}
