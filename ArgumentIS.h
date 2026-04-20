#pragma once
#include "Argument.h"
#include "StreamInterfaces.h"

class ArgumentIS : virtual public Argument, public IInputStream {
public:

	// Overriden. Enables ArgumentIS to provide data as a command's input stream.
	virtual Data* getInput() override = 0;

protected:

	ArgumentIS(std::string argText, bool optional = true);

	// Checks if given string is valid for its purposes. To be overriden.
	virtual bool checkIfValid(std::string) = 0;
};

inline ArgumentIS::ArgumentIS(std::string argText, bool optional) :Argument(argText, optional) {}
