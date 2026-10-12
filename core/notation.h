#pragma once
#include <optional>
#include <string>
#include <string_view>
#include "board.h"

// Writes a move in long algebraic (UCI) form, e.g. "e2e4", "e1g1", "e7e8q"
std::string moveToString(const Move& m);

// Finds the legal move matching text like "e2e4"; returns nothing if there isn't one
std::optional<Move> findMove(Board& b, std::string_view text);