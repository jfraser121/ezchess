#include <iostream>
#include "human_player.h"
#include "notation.h"

std::optional<Move> HumanPlayer::chooseMove(const Board& board) {
    Board copy = board;   // findMove needs a non-const board, so use a copy
    while (true) {
        std::cout << "Your move (e.g. e2e4, or 'quit'): ";
        std::string input;
        if (!std::getline(std::cin, input) || input == "quit") {
            return std::nullopt;
        }
        if (std::optional<Move> move = findMove(copy, input)) {
            return move;
        }
        std::cout << "Not a legal move, try again.\n";
    }
}