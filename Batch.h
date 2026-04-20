#pragma once
#include <vector>
#include "Command.h"
#include "Console.h"

class FormArg;

class Batch : public Command {

public:

	// Checks if given format is compatible with batch command. If so, creates an object of type Batch;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// Interprets each command line independently, one by one, until it reaches the end of the input stream. 
	// If any command line causes an error, it outputs its error message to its output stream and then continues with the next one.
	virtual void process() override;

protected:

	Batch(IInputStream* inputStr = Console::Instance(), IOutputStream* outputStr = Console::Instance());

	Batch(FormArg*, IOutputStream* outputStr = Console::Instance());

private:

	std::vector<std::string> loadCommands();

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Batch::registered = Creator::Register("batch", (CLIElement * (*) (CLIElement*)) & Batch::create);
