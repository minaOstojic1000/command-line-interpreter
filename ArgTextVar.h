#pragma once
#include <stdexcept>
#include "ArgumentIS.h"

class ArgTextVar : public ArgumentIS {
public:

	// Creates an object of type ArgTextVar.
	static CLIElement* create(std::string);

	virtual Data* getInput() override;

	// Overriden. Returns true.
	virtual bool endOfStream() override;

	// Overriden. Does nothing.
	virtual void clearErrorFlag() override;

protected:

	// Constructor: checks validity and, if valid, cuts string given as parameter to 'pure' text (without ")
	// otherwise - throws an exception.
	ArgTextVar(std::string, bool optional = true);
	
	// Checks if given parameter starts and ends with ".
	virtual bool checkIfValid(std::string) override;

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool ArgTextVar::registered = Creator::Register("argTextVar", (CLIElement * (*) (std::string)) & ArgTextVar::create);

inline CLIElement* ArgTextVar::create(std::string text) {
	return new ArgTextVar(text);
}

inline ArgTextVar::ArgTextVar(std::string text, bool optional) : 
	Argument(text.substr(1, text.size() - 2), optional), ArgumentIS(text.substr(1, text.size() - 2), optional) {
	if (checkIfValid(text)) {
		this->setName("argTextVar");
	}
	else
		throw 
		std::invalid_argument("Error: invalid format for command argument. It must begin and end with \".");
}

inline bool ArgTextVar::checkIfValid(std::string text) {
	if (text.size() >= 2 &&
		(text[0] == '\"' && text[text.size() - 1] == '\"'))
		return true;
	return false;
}

inline bool ArgTextVar::endOfStream() { return true; }

inline void ArgTextVar::clearErrorFlag() { }
