#pragma once
#include "Command.h"
#include "Console.h"

class FormOpt;

class FormOptArg;

class Head : public Command {

public:

	// Checks if given format is compatible with head command. If so, creates an object of type Head;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// From the text read from the input stream, it transfers the first few lines to its output stream, 
	// while ignoring the remaining content of the input stream.
	virtual void process() override;

protected:

	Head(FormOpt* frm, IInputStream* inputStr = Console::Instance(), IOutputStream* outputStr = Console::Instance());

	Head(FormOptArg* frm, IOutputStream* outputStr = Console::Instance());


private:

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Head::registered = Creator::Register("head", (CLIElement * (*) (CLIElement*)) & Head::create);