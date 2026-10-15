#pragma once
#include <optional>
#include <string>
#include "board.h"

struct SearchInfo {
	int depth = 0;
	int score = 0;
	uint64_t nodes = 0;
};

class Player {
public:
	virtual ~Player() = default;
	virtual std::optional<Move> chooseMove(const Board& b) = 0;
	virtual std::string name() const = 0;
	virtual SearchInfo lastSearchInfo() const { return {}; }
};