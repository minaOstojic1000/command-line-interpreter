#include "Console.h"
#include "Data.h"

Data* Console::getInput() {
	std::string line, input;
	while (!endOfStream()) {
		line = readLine();
		if (endOfStream()) continue;
		input += line + '\n';
	}
	clearErrorFlag();
	return new Data(input);
}

void Console::acceptResult(Data* result) { result->printData(std::cout); }

std::string Console::readLine() {
	std::string str = "";
	eof = false;
	if (!std::getline(std::cin, str, '\n'))
	{
		if (std::cin.eof())
			eof = true;
		else
			throw
			std::exception("Console system error: unknown exception occured in input.");
	}
	return str;
}
