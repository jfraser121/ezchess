#pragma once
#include <optional>
#include <string>
#include "board.h"

class Player {
public:
	virtual ~Player() = default;

	//propose a move for the side to move. return nothing to resign or quit
	virtual std::optional<Move> chooseMove(const Board& board) = 0;
	virtual std::string name() const = 0;
};