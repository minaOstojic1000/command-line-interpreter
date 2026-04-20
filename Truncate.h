#pragma once
#include "Command.h"

class FormArg;

class Truncate : public Command {

public:

	// Checks if given format is compatible with touch command. If so, creates an object of type Truncate;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// Clears the content of the file with the specified name in the current directory.
	virtual void process() override;

protected:

	Truncate(FormArg*);

private:

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Truncate::registered = Creator::Register("truncate", (CLIElement * (*) (CLIElement*)) & Truncate::create);
