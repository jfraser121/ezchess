#pragma once
#include "types.h"

class Chessman {
public:
	Chessman(Colour c) : colour(c) {}
	virtual ~Chessman() = default;
	virtual char symbol() const = 0;
	Colour getColour() const { return colour; }
protected:
	Colour colour;
};

class Pawn : public Chessman {
public:
	Pawn(Colour c) : Chessman(c) {}
	char symbol() const override;
};

class Knight : public Chessman {
public:
	Knight(Colour c) : Chessman(c) {}
	char symbol() const override;
};

class Bishop : public Chessman {
public:
	Bishop(Colour c) : Chessman(c) {}
	char symbol() const override;
};

class Rook : public Chessman {
public:
	Rook(Colour c) : Chessman(c) {}
	char symbol() const override;
};

class Queen : public Chessman {
public:
	Queen(Colour c) : Chessman(c) {}
	char symbol() const override;
};

class King : public Chessman {
public:
	King(Colour c) : Chessman(c) {}
	char symbol() const override;
};