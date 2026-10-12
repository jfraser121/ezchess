#include "random_bot.h"
#include "movegen.h"

std::optional<Move> RandomBot::chooseMove(const Board& board) {
    Board copy = board;
    std::vector<Move> moves = generateLegalMoves(copy);
    if (moves.empty()) {
        return std::nullopt;
    }
    std::uniform_int_distribution<size_t> pick(0, moves.size() - 1);
    return moves[pick(rng)];
}