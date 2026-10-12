#include "notation.h"
#include "movegen.h"

std::string moveToString(const Move& m) {
    std::string s = sqToString(m.from) + sqToString(m.to);

    if (m.promotion != PieceType::None) {
        // Promotions get a lowercase letter on the end: q, r, b or n
        s += toChar(Piece{ m.promotion, Colour::Black });
    }
    return s;
}

std::optional<Move> findMove(Board& b, std::string_view text) {
    for (const Move& m : generateLegalMoves(b)) {
        if (moveToString(m) == text) {
            return m;
        }
    }
    return std::nullopt;
}