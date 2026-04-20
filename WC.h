#pragma once

#include "Command.h"
#include "Console.h"

class FormOpt;

class FormOptArg;

class WC : public Command {

public:

	// Checks if given format is compatible with wc command. If so, creates an object of type WC;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// Counts either the words or all characters in the text read from the input character stream and outputs the count to its output stream.
	virtual void process() override;

protected:

	WC(FormOpt* frm, IInputStream* inputStr = Console::Instance(), IOutputStream* outputStr = Console::Instance());

	WC(FormOptArg* frm, IOutputStream* outputStr = Console::Instance());

private:

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool WC::registered = Creator::Register("wc", (CLIElement * (*) (CLIElement*)) & WC::create);