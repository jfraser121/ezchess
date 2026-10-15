#include <iostream>
#include <sstream>
#include <string>
#include <memory>
#include "board.h"
#include "notation.h"
#include "players/random_bot.h"
#include "players/greedy_bot.h"
#include "players/alphabeta_bot.h"

std::unique_ptr<Player> makeBot(const std::string& name) {
    if (name == "random")    return std::make_unique<RandomBot>();
    if (name == "greedy")    return std::make_unique<GreedyBot>();
    //if (name == "alphabeta") return std::make_unique<AlphaBetaBot>(4);
    return std::make_unique<GreedyBot>();          // default
}
//example inputs from uci: 
//  position startpos moves e2e4 e7e5 g1f3
//  position fen rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq e3 0 1 moves e7e5

void handlePosition(std::istringstream& ss, Board& board) {
    std::string token;
    ss >> token;                                    // "startpos" or "fen"

    if (token == "startpos") {
        board = Board();
        ss >> token;                                // the next word: "moves", if any
    }
    else if (token == "fen") {
        std::string fen, part;
        while (ss >> part && part != "moves") {     // a FEN has spaces in it, so gather its words
            fen += part + " ";
        }
        board = Board(fen);
        token = part;                               // "moves", if that's what stopped the loop
    }

    if (token == "moves") {
        std::string moveText;
        while (ss >> moveText) {                    // e2e4, then e7e5, then g1f3...
            std::optional<Move> m = findMove(board, moveText);
            if (!m) {
                std::cerr << "illegal move from GUI: " << moveText << '\n';
                break;
            }
            board.makeMove(*m);
        }
    }
}

int main(int argc, char* argv[]) {
    std::string botName = (argc > 1) ? argv[1] : "greedy";
    std::unique_ptr<Player> bot = makeBot(botName);

    Board board;
    std::string line;

    while (std::getline(std::cin, line)) {     // read one line
        std::istringstream ss(line);
        std::string command;
        ss >> command;                          // its first word

        if (command == "uci") {
            std::cout << "id name ezchess\n";
            std::cout << "id author Jonzo\n";
            std::cout << "option name Bot type combo default random var random var greedy var alphabeta\n";
            std::cout << "uciok" << std::endl;
        }
        else if (command == "setoption") {
            std::string word, name, value;
            ss >> word;                       // "name"
            while (ss >> word && word != "value") name += word;
            ss >> value;
            if (name == "Bot") bot = makeBot(value);   // e.g. returns std::unique_ptr<Player>
        }
        else if (command == "isready") {
            std::cout << "readyok" << std::endl;
        }
        else if (command == "ucinewgame") {
            board = Board();                    // fresh starting position
        }
        else if (command == "position") {
            handlePosition(ss, board);          // step 3
        }
        else if (command == "go") {
            std::optional<Move> move = bot->chooseMove(board);
            std::cout << "bestmove " << (move ? moveToString(*move) : "0000") << std::endl;
        }
        else if (command == "quit") {
            break;
        }
    }
}