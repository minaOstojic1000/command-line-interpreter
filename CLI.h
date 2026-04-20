#pragma once

#include <vector>
#include <string>
#include "Prompt.h"

class CLIElement;

class Creator;

class Console;

// control class
// simulates the whole process
class CLI {

public:

	// Returns the only instance of CLI class. Singleton DP;
	static CLI* Instance();

	// Simulates work of Command Line Interpreter. 
	// Accepts user input and executes command line if valid, otherwise catches and processes thrown exceptions.
	// Lastly, destroys all used objects.
	void simulate();

	// Returns prompt character.
	char getPromptChar();

	// Friend function that enables user to change prompt character via command prompt. 
	friend void Prompt::setPromptChar(CLI*);

private:

	CLI();

	std::vector<Command*> createCommands();

	std::vector<std::string> splitStringByPipe(std::string);

	Creator* creator = nullptr;

	std::vector<CLIElement*> currElements = {};

	char promptChar = '$';

	std::string cmdLine = "";

	int sizeBound = 512;

	void setPromptChar(char);
};

inline CLI::CLI() {}

inline CLI* CLI::Instance() {
	static CLI instance;
	return &instance;
}

inline char CLI::getPromptChar() { return this->promptChar; }

inline void CLI::setPromptChar(char c) { this->promptChar = c; }