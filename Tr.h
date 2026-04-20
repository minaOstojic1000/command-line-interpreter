#pragma once
#include "Command.h"
#include "Console.h"

class FormEmptyWW;

class FormArgWW;

class Tr : public Command {
public:

	// Checks if given format is compatible with tr command. If so, creates an object of type Tr;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// In the text read from the input stream, it finds all occurrences of the string what enclosed in quotes and replaces them with the string with also enclosed in quotes, 
	// then outputs the resulting text to its output stream. 
	// If the string with is not specified, the occurrences of what are simply removed from the input text.
	virtual void process() override;

protected:

	Tr(FormEmptyWW* frm, IInputStream* inputStr = Console::Instance(), IOutputStream* outputStr = Console::Instance());

	Tr(FormArgWW* frm, IOutputStream * outputStr = Console::Instance());

private:

	static bool registered;
};

inline bool Tr::registered = Creator::Register("tr", (CLIElement * (*) (CLIElement*)) & Tr::create);
