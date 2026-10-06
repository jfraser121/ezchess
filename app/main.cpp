#include "board.h"
#include <iostream>

int main() {
	//a test main. works! :)
	Board start;
	std::cout << start << '\n';


	Board tricky{ "r3k2r/8/8/8/4P3/8/8/R3K2R b KQkq e3 0 1" };
	std::cout << tricky << '\n';
}