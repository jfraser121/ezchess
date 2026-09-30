#include "chessmen.h"

char Pawn::symbol() const {
	return colour == Colour::White ? 'P' : 'p';
}

char Knight::symbol() const {
	return colour == Colour::White ? 'N' : 'n';
}

char Bishop::symbol() const {
	return colour == Colour::White ? 'B' : 'b';
}

char Rook::symbol() const {
	return colour == Colour::White ? 'B' : 'b';
}

char Queen::symbol() const {
	return colour == Colour::White ? 'B' : 'b';
}

char King::symbol() const {
	return colour == Colour::White ? 'B' : 'b';
}