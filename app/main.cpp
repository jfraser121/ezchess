// app/main.cpp
#include <algorithm>
#include <iostream>
#include <map>
#include "board.h"
#include "movegen.h"
#include "notation.h"
#include "players/human_player.h"
#include "players/random_bot.h"

void playGame(Player& white, Player& black) {
    Board board;
    std::map<std::string, int> seen;

    while (true) {
        std::cout << '\n' << board << '\n';

        std::vector<Move> legal = generateLegalMoves(board);
        Colour toMove = board.sideToMove();
        Player& current = (toMove == Colour::White) ? white : black;

        if (legal.empty()) {
            if (isInCheck(board, toMove)) {
                std::cout << "Checkmate! " << current.name() << " lost.\n";
            }
            else {
                std::cout << "Stalemate: it's a draw.\n";
            }
            return;
        }

        if (board.halfmoves() >= 100) {
            std::cout << "Draw by the 50-move rule.\n";
            return;
        }
        if (insufficientMaterial(board)) {
            std::cout << "Draw by insufficient material.\n";
            return;
        }
        if (++seen[board.toString()] >= 3) {
            std::cout << "Draw by threefold repetition.\n";
            return;
        }

        std::optional<Move> move = current.chooseMove(board);
        if (!move) {
            std::cout << current.name() << " resigned.\n";
            return;
        }

        // The referee's check: never trust a player's move
        if (std::find(legal.begin(), legal.end(), *move) == legal.end()) {
            std::cout << current.name() << " made an illegal move (" << moveToString(*move) << ") and forfeits.\n";
            return;
        }

        std::cout << current.name() << " plays " << moveToString(*move) << '\n';
        board.makeMove(*move);
    }
}

int main() {
    //HumanPlayer you("you");
    RandomBot bot2("charlie");
    RandomBot bot1("greg");
    playGame(bot1, bot2);
}