#pragma once
#include "board.h"

// returns score in centipawns from side to move's pov
// positive means stm is better
int evaluate(const Board& b);

constexpr int pieceValue(PieceType type) {
    switch (type) {
        case PieceType::Pawn:   return 100;
        case PieceType::Knight: return 320;
        case PieceType::Bishop: return 330;
        case PieceType::Rook:   return 500;
        case PieceType::Queen:  return 900;
        default:                return 0;    // King and None aren't counted as material
    }
}