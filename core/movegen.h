#pragma once
#include <vector> 
#include "board.h"

std::vector<Move> generateLegalMoves(Board& b);
std::vector<Move> generateLegalCaptures(Board& b);
std::vector<Move> generatePseudoLegalMoves(const Board& b);
bool isSquareAttacked(const Board& b, Square sq, Colour by);
bool isInCheck(const Board& b, Colour c);
bool insufficientMaterial(const Board& b);