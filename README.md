# ezchess
 
A chess engine written from scratch in modern C++ (C++20). It has complete legal move generation, an alpha-beta search, and a UCI interface, so you can play it inside any standard chess GUI.
 
I built it to learn C++ properly, with a focus on clean object-oriented design: every kind of player, human or bot, implements one `Player` interface, so they can all be swapped in and out of the same game loop.
 
## Features
 
- **Full chess rules:** castling, en passant, promotion, check, checkmate and stalemate, plus draws by the 50-move rule, threefold repetition and insufficient material.
- **Verified move generation:** passes the standard [perft](https://www.chessprogramming.org/Perft_Results) suite, including the tricky "Kiwipete" position, to depth 5 (4.8 million positions from the start position).
- **Search:** negamax with alpha-beta pruning, MVV-LVA move ordering (try the biggest captures with the cheapest pieces first), and quiescence search, which keeps following captures so the engine doesn't stop thinking halfway through an exchange.
- **Interchangeable bots** behind a shared `Player` interface (runtime polymorphism):
  - `random`: plays any legal move
  - `greedy`: picks the best-looking move one move ahead
  - `alphabeta`: searches several moves deep (depth 1–8)
- **UCI support:** works with GUIs such as [Cute Chess](https://cutechess.com/), [Arena](http://www.playwitharena.de/) and [En Croissant](https://encroissant.org/), with options to choose the bot and the search depth.
- **Unit tests** for the board, move generation and evaluation.
 
## Project structure
 
```
core/            the engine itself (built as a library)
  board.*        board state, FEN loading, make/unmake move
  movegen.*      legal move generation, check detection, draw rules
  notation.*     converting moves to and from text (e.g. e2e4)
  engine/eval.*  position evaluation
  players/       Player interface, plus human, random, greedy and alpha-beta players
app/             terminal program that plays a game and prints the board each move
uci/             UCI front end for chess GUIs
tests/           unit tests and the perft suite
```
 
## Building
 
You need CMake 3.20+ and a C++20 compiler (GCC, Clang or MSVC).
 
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```
 
On Windows you can also open the folder in Visual Studio, which picks up `CMakePresets.json`.
 
This builds four programs:
 
| Program  | What it does |
|----------|--------------|
| `chess`  | plays a game in the terminal, printing the board after every move |
| `uci`    | the engine in UCI mode, for chess GUIs |
| `tests`  | runs the unit tests |
| `perft`  | checks move generation against known move counts |
 
## Usage
 
**Play against it in a GUI:** add the `uci` executable as a new engine in your GUI, then set the `Bot` option to `alphabeta` and choose a `Depth`.
 
**Talk to it directly:**
 
```
$ ./build/uci
uci
setoption name Bot value alphabeta
setoption name Depth value 5
position startpos
go
info depth 5 score cp 0 nodes 25251 time 46 pv b1c3
bestmove b1c3
```
 
**Run the tests:**
 
```sh
./build/tests
./build/perft
```
 
## Performance
 
On a modest 2-core cloud machine, perft runs at roughly **9 million positions per second** (start position, depth 5: 4,865,609 positions in about 0.5 s). A depth-5 alpha-beta search from the start position takes under 50 ms.
 
## Next steps
 
- Iterative deepening and time management, so it can play under a clock
- A transposition table using Zobrist hashing
- Piece-square tables, to reward good piece placement as well as material
- Bitboards, for faster move generation
