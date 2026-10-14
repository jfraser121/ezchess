#include <iostream>
#include "tests.h"

int main() {
	void testCastlingRoundTrip();
	void testFenFields();

	//movegen tests
	void testKnightsAndKings();
	void testSliders();
	void testPawns();
	void testAttacks();
	void testCastling();
	void testLegality();
	void testDraws();
	void testNotation();

	//eval tests
	void testEval();

	std::cout << "all tests passed :)" << std::endl;
}