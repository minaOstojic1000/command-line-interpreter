// needs C++20 standard
#include <iostream>
#include <stdexcept>
#include "CLI.h"

int main() {
	try {
		CLI* cliSim = CLI::Instance();
		cliSim->simulate();
	}
	catch (std::exception& e) {
		std::cout << e.what();
	}
	return 0;
}