#pragma once

#include "Command.h"
#include "Console.h"

class FormEmpty;

class FormArg;

class Echo: public Command {

public:

	// Checks if given format is compatible with echo command. If so, creates an object of type Echo;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// Sends data from input to output without changing anything.
	virtual void process() override;

protected:

	Echo(IInputStream* inputStr = Console::Instance(), IOutputStream* outputStr = Console::Instance());

	Echo(FormArg* frm, IOutputStream* outputStr = Console::Instance());

private:

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Echo::registered = Creator::Register("echo", (CLIElement* (*) (CLIElement*)) & Echo::create);

