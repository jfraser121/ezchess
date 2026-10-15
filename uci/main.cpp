#include <chrono>
#include <iostream>
#include <memory>
#include <optional>
#include <sstream>
#include <string>
#include "board.h"
#include "notation.h"
#include "players/random_bot.h"
#include "players/greedy_bot.h"
#include "players/alphabeta_bot.h"

// Builds the bot with the given name ("random", "greedy" or "alphabeta")
std::unique_ptr<Player> makeBot(const std::string& name, int depth) {
    if (name == "random")    return std::make_unique<RandomBot>();
    if (name == "greedy")    return std::make_unique<GreedyBot>();
    if (name == "alphabeta") return std::make_unique<AlphaBetaBot>(depth);
    return std::make_unique<RandomBot>();                 // default
}

// Handles: position startpos [moves ...]   or   position fen <fen> [moves ...]
void handlePosition(std::istringstream& ss, Board& board) {
    std::string token;
    ss >> token;                                          // "startpos" or "fen"

    if (token == "startpos") {
        board.loadFEN(Board::START_FEN);
        ss >> token;                                      // "moves", if any follow
    }
    else if (token == "fen") {
        std::string fen, part;
        while (ss >> part && part != "moves") {           // gather the FEN's words
            fen += part + " ";
        }
        board.loadFEN(fen);
        token = part;                                     // "moves", if that's what stopped the loop
    }

    if (token == "moves") {
        std::string moveText;
        while (ss >> moveText) {
            std::optional<Move> m = findMove(board, moveText);
            if (!m) {
                std::cerr << "illegal move from GUI: " << moveText << '\n';
                break;
            }
            board.makeMove(*m);
        }
    }
}

int main() {
    // Settings: the bot can come from the command line, or later from a UCI option
    std::string botName = "random";
    int depth = 4;
    std::unique_ptr<Player> bot = makeBot(botName, depth);

    Board board;
    std::string line;

    while (std::getline(std::cin, line)) {
        std::istringstream ss(line);
        std::string command;
        ss >> command;

        if (command == "uci") {
            std::cout << "id name ezchess\n";
            std::cout << "id author Jonzo\n";
            std::cout << "option name Bot type combo default random var random var greedy var alphabeta\n";
            std::cout << "option name Depth type spin default 4 min 1 max 8\n";
            std::cout << "uciok" << std::endl;
        }
        else if (command == "setoption") {
            // Format: setoption name <name> value <value>
            std::string word, name, value;
            ss >> word;                                   // "name"
            while (ss >> word && word != "value") {
                name += word;                             // the option's name (one word for ours)
            }
            ss >> value;

            if (name == "Bot") {
                botName = value;
            }
            else if (name == "Depth") {
                depth = std::stoi(value);
            }
            bot = makeBot(botName, depth);
            std::cout << "info string Bot: " << bot->name() << ", depth " << depth << std::endl;
        }
        else if (command == "isready") {
            std::cout << "readyok" << std::endl;
        }
        else if (command == "ucinewgame") {
            board.loadFEN(Board::START_FEN);
        }
        else if (command == "position") {
            handlePosition(ss, board);
        }
        else if (command == "go") {
            auto start = std::chrono::steady_clock::now();
            std::optional<Move> move = bot->chooseMove(board);
            auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(
                std::chrono::steady_clock::now() - start).count();

            if (move) {
                SearchInfo info = bot->lastSearchInfo();
                std::cout << "info depth " << info.depth
                    << " score cp " << info.score
                    << " nodes " << info.nodes
                    << " time " << ms
                    << " pv " << moveToString(*move) << '\n';
            }
            std::cout << "bestmove " << (move ? moveToString(*move) : "0000") << std::endl;
        }
        else if (command == "quit") {
            break;
        }
    }
}