#pragma once
#include "Command.h"

class FormArg;

class Rm : public Command {

public:

	// Checks if given format is compatible with rm command. If so, creates an object of type Rm;
	// otherwise - throws an exception.
	static CLIElement* create(Format*);

	// Deletes the file with the specified name (removes the file from the file system) from the current directory.
	virtual void process() override;

protected:

	Rm(FormArg*);

private:

	// Registers class via dynamic initialization in Creator's map(name + pointer to create function).
	static bool registered;
};

inline bool Rm::registered = Creator::Register("rm", (CLIElement * (*) (CLIElement*)) & Rm::create);
